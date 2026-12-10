#pragma once

/*
RAII wrapper for initializing and cleaning up libcurl's global state.
*/
class CurlGlobal {
    public:
        CurlGlobal();

        ~CurlGlobal();

        CurlGlobal(const CurlGlobal&) = delete;
        CurlGlobal& operator=(const CurlGlobal&) = delete;
};