include "client.pxd"

cdef class TurboQueue
cdef class TurboEngine


cdef extern from "engine.h" nogil:
    ctypedef struct turbo_engine_t:
        pass

    turbo_engine_t* turbo_engine_create(const char* protocol, const char* host, int port, int num_threads)
    int turbo_engine_run(turbo_engine_t* engine)
    int turbo_engine_stop(turbo_engine_t* engine)
    void turbo_engine_destroy(turbo_engine_t** engine)
    turbo_queue_t* turbo_engine_get_queue(turbo_engine_t* egnine, const char* name)

cdef class TurboEngine:
    cdef turbo_engine_t* handle

    cdef turbo_queue_t* _get_queue(self, bytes name)

cdef class TurboQueue:
    cdef turbo_queue_t* handle
