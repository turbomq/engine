cdef bytes _to_bytes(object value):
    if isinstance(value, bytes):
        return value
    if isinstance(value, str):
        return value.encode('utf-8')
    raise TypeError('expected str or bytes')


cdef class TurboMessage:
    """
    It contains message data like creation date, address and the content.

    Example:
    >>> message = queue.pop('topic', 1)
    >>> print(message.creation_date, message.address, message.content)
    """
    def __cinit__(self, time_t creation_date, uint64_t address, bytes content):
        self.content = content
        self.address = b'127.0.0.1'
        self.creation_date = creation_date

cdef TurboMessage turbo_message_detach(turbo_message_t* message):
    cdef char* data = <char*>message.content
    cdef bytes content = data[:message.size]
    cdef TurboMessage result = TurboMessage(message.creation_date, message.address, content)
    with nogil:
        turbo_message_destroy(&message)
    return result;
