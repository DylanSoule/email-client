#pragma once

#include "../email/EmailAccount.h"

/*
Stores result of imap transaction
*/
struct ImapResult {
    bool success = false;
    std::string error;
};

struct ImapOperation {
    EmailAccount& account;
    std::string mailbox;
    std::string operation;
};

class ImapTransport {
    virtual ~ImapTransport() = default;

    virtual ImapResult prepare(
        std::string mailbox,
        ImapOperation operation
    ) = 0;
};