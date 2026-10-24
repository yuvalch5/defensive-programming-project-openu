import os

from checksum.cksum import memcrc
from crypto.aes_chunk_decryptor import AESChunkDecryptor

CLIENT_FILES_FOLDER = "client_files"
MAX_TOTAL_PACKETS_AMOUNT = 65535 # total packets are represented by 2 bytes, the largest number that can be represented by it is 65535
CHUNK_BYTES_SIZE = 4096 # every file is sent in blocks of 4096 bytes
MAX_FILE_BYTES = MAX_TOTAL_PACKETS_AMOUNT * CHUNK_BYTES_SIZE # the max file size that can be received

# A class which handles the process of receiving several packets to build a full file sent by the client
class FileFromClient:
    def __init__(self, client_name, file_name, aes_key, original_size, total_packets_amount):
        if original_size > MAX_FILE_BYTES:
            raise ValueError(f"File '{file_name}' is too large, expected max of {MAX_FILE_BYTES} bytes, got {original_size} bytes")

        self.original_size = original_size
        if "/" in client_name or "\\" in client_name or client_name in (".", ".."):
            raise ValueError(f"Client name '{client_name}' is invalid because it contains path related chars")
        self.client_name = client_name
        self.total_packets_amount = total_packets_amount
        self.decryptor = AESChunkDecryptor(aes_key)
        self.current_packet_number = 1
        # The file should have been sent from the server without the path prefix, if it still somehow was sent with the prefix, raise an error
        # in linux "." - this directory, ".." - the parent directory, "/" - path seperator
        # in windows "\\" - path seperator
        if "/" in file_name or "\\" in file_name or file_name in (".", ".."):
            raise ValueError(f"File name '{file_name}' is invalid because it contains path related chars")
        self.file_name = file_name

        # Create the client files folder if it doesn't already exist
        if not os.path.exists(CLIENT_FILES_FOLDER):
            os.mkdir(CLIENT_FILES_FOLDER)

        current_client_folder = os.path.join(CLIENT_FILES_FOLDER, client_name)
        if not os.path.exists(current_client_folder):
            os.mkdir(current_client_folder)

        self.file_path = os.path.join(current_client_folder, self.file_name)
        # write binary mode
        # ruff recommended to change to "with open( ..." but the file stays open between packets and is closed by finish_receiving_file or abort_receiving_file so it could not use it here and decided to mute it
        self.file = open(self.file_path, "wb") # noqa: SIM115
        self.bytes_written = 0 # for tracking the amount of bytes already written to track when the full file is received

    # used for when receiving the full file fails unexpectedly
    # in that case the partial file is closed and then deleted
    def abort_receiving_file(self):
        try:
            self.file.close()
            os.remove(self.file_path)
        except OSError as error:
            print(f"Could not delete the partial file '{self.file_path}': {error}")



    def write_packet(self, packet_number, packet_content):
        if packet_number != self.current_packet_number:
            raise ValueError(f"Expected to receive packet number {self.current_packet_number}, got {packet_number}")

        decrypted = self.decryptor.decrypt_chunk(packet_content)

        # write only the real content, the rest of the last packet is the AES padding
        bytes_left = self.original_size - self.bytes_written
        decrypted = decrypted[:bytes_left]

        self.file.write(decrypted) # write the decrypted packet content into the file
        self.bytes_written += len(decrypted) # track the current amount of bytes that were already written
        self.current_packet_number += 1


    # check if all the packets were received and written to the file
    def is_finished_receiving_file(self):
        return self.current_packet_number > self.total_packets_amount

    # received all the packets, finish writing and close the file
    def finish_receiving_file(self):
        if self.bytes_written != self.original_size:
            raise ValueError(f"Expected to receive {self.original_size} bytes for file '{self.file_name}', got {self.bytes_written}")
        self.file.close()

    # read the saved file and calculate its CRC, so it can be sent to the client for verification
    def calculate_file_crc(self):
        with open(self.file_path, "rb") as file:
            file_content = file.read(MAX_FILE_BYTES) # also prevent the read function to read files larger than the max allowed size in case a malicious user somehow bypasses the check in the constructor

        return memcrc(file_content)







