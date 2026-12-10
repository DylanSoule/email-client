#pragma once

#include <string>

#include "../email/EmailAccount.h"

struct SmtpData; //forward declaration

/*
Stores result of smtp transaction
*/
struct SmtpResult {
    bool success = false;
    std::string error;
};

/*
Interface for delivering a prepared SMTP message through a transport implementation.
*/
class SmtpTransport {
public:
    virtual ~SmtpTransport() = default;

    virtual SmtpResult prepare(
        const SmtpData& message, 
        EmailAccount& account) = 0;
};
