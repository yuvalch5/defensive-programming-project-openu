from Crypto.Random import get_random_bytes

AES_KEY_SIZE = 32  # AES-256

# generates a random AES-256 key for a client session
def create_aes_key():
    return get_random_bytes(AES_KEY_SIZE) # randomly generate 32 bytes of aes key