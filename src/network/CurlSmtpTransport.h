#pragma once

#include <string>

#include "SmtpTransport.h"
#include "../transfer/SmtpClient.h"
#include "../email/EmailAccount.h"
#include "CurlMulti.h"

/*
Implements SMTP message delivery through libcurl using a shared multi interface.
*/
class CurlSmtpTransport : public SmtpTransport {
    public:
        CurlSmtpTransport(CurlMulti& multi);

        /*
        Configures and runs a libcurl transfer for the supplied SMTP message.
        */
        SmtpResult prepare (
            const SmtpData& message, 
            EmailAccount& account) override;

    private:
        CurlMulti& multi_;

        // Gives libcurl the bytes that it needs to copy for each packet
        static size_t payloadCallBack(char *buffer, size_t size, size_t nmemb, void *userp);
};