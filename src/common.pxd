include "common.pxi"

cdef class TurboMessage:
    cdef public bytes content
    cdef public bytes address
    cdef public time_t creation_date
