import math

p1 = 10007
p2 = 10009


def isPrime(n: int):
    if n<=1:
        return False

    prime = True

    for i in range(2, int(pow(n,0.5)) + 1):
        if n % i == 0:
            prime = False
            break
    return (prime)


def getPubPrivN(p1, p2):


    N = p1 * p2
        
    euler = (p1-1)*(p2-1)
    
    print("N: ", N)
    print("numero de numeros primeos de 1 até N,  euler: ", euler)
    Pkey = N//2
    while not isPrime(Pkey): 
        Pkey-=1
    
    print(f"Escolher um número de 1 a {euler}, que não seja multiplo de {euler}, por exemplo: {Pkey}")
    
    print(f"Formula Pkey * privKey mod fi(N) = 1, logo {Pkey} * d mod 120 = 1")
    privKey = 1
    while (Pkey * privKey) % euler != 1:
        privKey += 1
    
    print(privKey)
    return Pkey, privKey, N

bob = getPubPrivN(p1,p2)
P_bob, priv_bob, N_bob = bob

p3 = 10037
p4 = 10039


alice = getPubPrivN(p3,p4)
P_alice, priv_alice, N_alice = alice


print(bob)
print(alice)
frase = "Olá tudo bem?"
dados_bytes = frase.encode('utf-8')
max_bytes = (N_alice.bit_length() - 1) // 8  

blocos_bytes = [dados_bytes[i:i+max_bytes] for i in range(0, len(dados_bytes), max_bytes)]
blocos_M = [int.from_bytes(b, 'big') for b in blocos_bytes]

blocos_C = [pow(M, P_alice, N_alice) for M in blocos_M]

print("Blocos encriptados (C):", blocos_C)

blocos_D = [pow(C, priv_alice, N_alice) for C in blocos_C]

partes_bytes = []
for D in blocos_D:
    tamanho_bytes = (D.bit_length() + 7) // 8
    partes_bytes.append(D.to_bytes(tamanho_bytes, byteorder='big'))

bytes_totais = b"".join(partes_bytes)
texto_final = bytes_totais.decode('utf-8')
print("Texto recuperado:", texto_final)
