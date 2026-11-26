#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/sha.h>

int main(void){
  //
  //
  //
  //                          |    
  //                          |         /
  //                         /|\       / 
  //                     ___/ | \___  / 
  //                    /     |     \/ 
  //                  _/      |    
  //                _/        |    
  //               |          |
  //               |          |
  //   ----------------------------------------------
  //               |          |  ___/\
  //               |_         | /     \ 
  //                 \_       |/       \
  //                   \     /|         \
  //                    \___/ |
  //                     
  //
  //
  // y^2 = x^3 + ax + b 
  // y^2 = x³+ 2x + 2
  // x  = 9 → 729 + 18 +2  = 24 mod 29
  // y =    → y^2 mod 29 = y 13 → 13 * 13 = 140 + 29 
  //
  // p = 29; 
    
  int G_x = 9; 
  int G_y = 13; 

  int private_key = 4;

  int G_linha_x = 22;
  int G_linha_y = 14;
  

  int G_linha_alice_x = 3;
  int G_linha_alice_y = 21;

  unsigned char texto_limpo[64];
  const char* message = "09dtAuJU7UAlIUmvLTly1xr6oHnP7RL+PKZjG+XLa9c=";
 EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, chave_aes128, iv);

    EVP_DecryptUpdate(ctx, texto_limpo, &len, cifrado, sizeof(cifrado));
    texto_len = len;

    // Finalizar (remove automaticamente o padding PKCS#7)
    if (EVP_DecryptFinal_ex(ctx, texto_limpo + len, &len) <= 0) {
        printf("Erro ao decifrar (chave ou IV incorretos)!\n");
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    texto_len += len;
    texto_limpo[texto_len] = '\0';

     printf("Mensagem decifrada: %s\n", texto_limpo);

    EVP_CIPHER_CTX_free(ctx);
  return 0;
}
