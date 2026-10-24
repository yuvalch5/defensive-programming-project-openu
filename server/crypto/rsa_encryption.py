from Crypto.Cipher import PKCS1_OAEP
from Crypto.Hash import SHA1
from Crypto.PublicKey import RSA


class RSAEncryption:
    def __init__(self, public_key_bytes):
        public_key = RSA.import_key(public_key_bytes) # convert bytes to key object
        self.cipher = PKCS1_OAEP.new(public_key, hashAlgo=SHA1) # builds the encryption object with the SHA1 hashing algorithm for the intended public key

    def rsa_encrypt(self, data):
        return self.cipher.encrypt(data) # encrypt the inserted data on top of the allocated public key
