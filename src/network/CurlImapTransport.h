#pragma once

#include "ImapTransport.h"
#include "CurlMulti.h"

class CurlImapTransport : public ImapTransport {
    public:
        CurlImapTransport(CurlMulti& multi);

        virtual ImapResult prepare(
            std::string mailbox,
            ImapOperation operation
        ) override;
    private:
        CurlMulti multi_;

        // Gives libcurl the bytes that it needs to copy for each packet
        static size_t payloadCallBack(char *buffer, size_t size, size_t nmemb, void *userp);
};