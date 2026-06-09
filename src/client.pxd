include "common.pxi"
include "common.pxd"

cdef class TurboClient:
    cdef object socket
    cdef object lock
    cdef public bytes url
    cdef int socket_fd

    cdef int push(self, char* qname, char* topic, bytes data) except -1
    cdef TurboMessage pop(self, char* qname, char* topic, int8_t timeout)
    cdef turbo_message_t* _pop(self, char* qname, char* topic, int8_t timeout)

cdef class TurboWQueue:
    cdef TurboClient client
    cdef bytes name
