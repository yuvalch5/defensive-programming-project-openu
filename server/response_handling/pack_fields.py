NAME_SIZE = 255

# packs a name field to 255 bytes with a null terminator, and pads with zeroes if the name is shorter than 255 bytes
def pack_name_field(name, field_size=NAME_SIZE):
    name_bytes = name.encode("ascii")

    if len(name_bytes) >= field_size:
        raise ValueError(f"Name '{name}' is too long for a field of {field_size} bytes")

    # the first zero is the null terminator, the rest are the padding
    padding = bytes(field_size - len(name_bytes))
    padded_name_bytes = name_bytes + padding

    return padded_name_bytes