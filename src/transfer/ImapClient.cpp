

#include "ImapClient.h"

#include "../email/EmailAccount.h"


ImapClient::ImapClient(
    const EmailAccount& account
) : account_(account) {}

