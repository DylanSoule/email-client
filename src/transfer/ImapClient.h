#pragma once


#include "../email/EmailAccount.h"
#include "../network/ImapTransport.h"


class ImapClient {
    public:
        // Pass inputs to class variables
        ImapClient(
            const EmailAccount& account
        );

        /*
        Compare current database with the remote imap server and pull new messages
        */
        void pullNew(
            bool pull_all = false,
            std::string mbox = NULL
        );

        /*
        Update the current database flags(read, ect.)
        */
        void update_flags();

        /*
        Compares database to remote imap when uid validity changes to update
        all locally stored ids to match the server
        */
        void update_uids(std::string mailbox);
    private:
        const EmailAccount& account_;

        /*
        With the updated data(new emails or updated flags) work with database classes
        to update and populate database and subsequently update UI
        */
        void update_database();
};