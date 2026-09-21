from Crypto.Cipher import AES

AES_KEY_SIZE = 32
IV = bytes(AES.block_size) # create a sequence of 16 (AES.block_size) zeroed bytes

# decrypts a file that arrives as several packets encrypted by AES-CBC
class AESChunkDecryptor:
    def __init__(self, aes_key):
        if len(aes_key) != AES_KEY_SIZE:
            raise ValueError(f"AES key must be {AES_KEY_SIZE} bytes, got {len(aes_key)} bytes")

        # AES.MODE_CBC - the mode which allows concatenating packets to each other to receive the full file
        self.cipher = AES.new(aes_key, AES.MODE_CBC, IV)

    # decrypts one chunk, the cipher keeps the chain state between the calls when using the AES.MODE_CBC
    def decrypt_chunk(self, chunk):
        return self.cipher.decrypt(chunk)