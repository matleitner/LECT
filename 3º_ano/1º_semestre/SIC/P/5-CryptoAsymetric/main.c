#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/rand.h>

#define AES_KEY_SIZE 16 // 128 bits = 16 bytes
#define AES_IV_SIZE  16 // Bloco AES = 16 bytes
#define BUFFER_SIZE  4096

static EVP_PKEY *load_key(FILE *fp, int is_private) {
    EVP_PKEY *pkey = is_private
        ? PEM_read_PrivateKey(fp, NULL, NULL, NULL)
        : PEM_read_PUBKEY(fp, NULL, NULL, NULL);
    fclose(fp);
    return pkey;
}

static size_t rsa_encrypt(EVP_PKEY *pub, const unsigned char *msg, size_t msg_len, unsigned char **out) {
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new(pub, NULL);
    if (!ctx || EVP_PKEY_encrypt_init(ctx) <= 0) return 0;
    if (EVP_PKEY_CTX_set_rsa_padding(ctx, RSA_PKCS1_OAEP_PADDING) <= 0) return 0;

    size_t out_len = 0;
    if (EVP_PKEY_encrypt(ctx, NULL, &out_len, msg, msg_len) <= 0) return 0;
    *out = malloc(out_len);
    if (!*out || EVP_PKEY_encrypt(ctx, *out, &out_len, msg, msg_len) <= 0) {
        free(*out);
        *out = NULL;
        return 0;
    }
    EVP_PKEY_CTX_free(ctx);
    return out_len;
}

static size_t rsa_decrypt(EVP_PKEY *priv, const unsigned char *enc, size_t enc_len, unsigned char **out) {
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new(priv, NULL);
    if (!ctx || EVP_PKEY_decrypt_init(ctx) <= 0) return 0;
    if (EVP_PKEY_CTX_set_rsa_padding(ctx, RSA_PKCS1_OAEP_PADDING) <= 0) return 0;

    size_t out_len = 0;
    if (EVP_PKEY_decrypt(ctx, NULL, &out_len, enc, enc_len) <= 0) return 0;
    *out = malloc(out_len);
    if (!*out || EVP_PKEY_decrypt(ctx, *out, &out_len, enc, enc_len) <= 0) {
        free(*out);
        *out = NULL;
        return 0;
    }
    EVP_PKEY_CTX_free(ctx);
    return out_len;
}

// Encripta ficheiro com AES-128-CBC e guarda a chave AES encriptada com RSA no início
int hybrid_encrypt(const char *in_file, const char *out_file, EVP_PKEY *pub_key) {
    unsigned char aes_key[AES_KEY_SIZE];
    unsigned char iv[AES_IV_SIZE];

    // 1. Gerar chave AES-128 e IV aleatórios
    if (RAND_bytes(aes_key, sizeof(aes_key)) != 1 || RAND_bytes(iv, sizeof(iv)) != 1) {
        return 0;
    }

    // 2. Encriptar a chave AES com a chave pública RSA
    unsigned char *enc_aes_key = NULL;
    size_t enc_key_len = rsa_encrypt(pub_key, aes_key, sizeof(aes_key), &enc_aes_key);
    if (enc_key_len == 0) return 0;

    FILE *fin = fopen(in_file, "rb");
    FILE *fout = fopen(out_file, "wb");
    if (!fin || !fout) {
        free(enc_aes_key);
        if (fin) fclose(fin);
        if (fout) fclose(fout);
        return 0;
    }

    // 3. Escrever cabeçalho: [tamanho_chave_rsa][chave_aes_encriptada][iv]
    fwrite(&enc_key_len, sizeof(size_t), 1, fout);
    fwrite(enc_aes_key, 1, enc_key_len, fout);
    fwrite(iv, 1, sizeof(iv), fout);
    free(enc_aes_key);

    // 4. Inicializar contexto AES-128-CBC
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, aes_key, iv);

    unsigned char in_buf[BUFFER_SIZE];
    unsigned char out_buf[BUFFER_SIZE + EVP_MAX_BLOCK_LENGTH];
    size_t bytes_read;
    int out_len;

    while ((bytes_read = fread(in_buf, 1, sizeof(in_buf), fin)) > 0) {
        EVP_EncryptUpdate(ctx, out_buf, &out_len, in_buf, (int)bytes_read);
        fwrite(out_buf, 1, out_len, fout);
    }

    // Finalizar (trata do padding PKCS#7 do último bloco)
    EVP_EncryptFinal_ex(ctx, out_buf, &out_len);
    fwrite(out_buf, 1, out_len, fout);

    EVP_CIPHER_CTX_free(ctx);
    fclose(fin);
    fclose(fout);
    return 1;
}

// Desencripta a chave AES com RSA e depois desencripta o resto do ficheiro para stdout
int hybrid_decrypt(const char *enc_file, EVP_PKEY *priv_key) {
    FILE *fin = fopen(enc_file, "rb");
    if (!fin) return 0;

    // 1. Ler cabeçalho: [tamanho_chave_rsa][chave_aes_encriptada][iv]
    size_t enc_key_len = 0;
    if (fread(&enc_key_len, sizeof(size_t), 1, fin) != 1) {
        fclose(fin);
        return 0;
    }

    unsigned char *enc_aes_key = malloc(enc_key_len);
    unsigned char iv[AES_IV_SIZE];
    if (!enc_aes_key ||
        fread(enc_aes_key, 1, enc_key_len, fin) != enc_key_len ||
        fread(iv, 1, sizeof(iv), fin) != sizeof(iv)) {
        free(enc_aes_key);
        fclose(fin);
        return 0;
    }

    // 2. Desencriptar a chave AES-128 usando a chave privada RSA
    unsigned char *aes_key = NULL;
    size_t aes_key_len = rsa_decrypt(priv_key, enc_aes_key, enc_key_len, &aes_key);
    free(enc_aes_key);

    if (aes_key_len != AES_KEY_SIZE) {
        free(aes_key);
        fclose(fin);
        return 0;
    }

    // 3. Inicializar contexto AES-128-CBC para desencriptar
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, aes_key, iv);

    unsigned char in_buf[BUFFER_SIZE];
    unsigned char out_buf[BUFFER_SIZE + EVP_MAX_BLOCK_LENGTH];
    size_t bytes_read;
    int out_len;

    while ((bytes_read = fread(in_buf, 1, sizeof(in_buf), fin)) > 0) {
        EVP_DecryptUpdate(ctx, out_buf, &out_len, in_buf, (int)bytes_read);
        fwrite(out_buf, 1, out_len, stdout);
    }

    if (EVP_DecryptFinal_ex(ctx, out_buf, &out_len) <= 0) {
        fprintf(stderr, "\nErro na desencriptação (padding inválido ou ficheiro corrompido).\n");
    } else {
        fwrite(out_buf, 1, out_len, stdout);
    }

    EVP_CIPHER_CTX_free(ctx);
    free(aes_key);
    fclose(fin);
    return 1;
}

int main(int argc, char **argv) {
    if (argc < 5) {
        printf("Uso: %s <ficheiro_original> <pubKey.pem> <ficheiro_encriptado> <privKey.pem>\n", argv[0]);
        return -1;
    }

    FILE *fptr_pubkey = fopen(argv[2], "r");
    FILE *fptr_privkey = fopen(argv[4], "rb");
    if (!fptr_pubkey || !fptr_privkey) {
        printf("Erro ao abrir ficheiros de chaves.\n");
        return -1;
    }

    EVP_PKEY *public_key = load_key(fptr_pubkey, 0);
    EVP_PKEY *private_key = load_key(fptr_privkey, 1);

    if (!hybrid_encrypt(argv[1], argv[3], public_key)) {
        printf("Erro ao encriptar.\n");
        return -1;
    }

    if (!hybrid_decrypt(argv[3], private_key)) {
        printf("Erro ao desencriptar.\n");
        return -1;
    }

    EVP_PKEY_free(public_key);
    EVP_PKEY_free(private_key);
    return 0;
}

