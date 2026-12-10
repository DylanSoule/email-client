#include <vector>
#include <string>
#include <stdexcept>

#include "SmtpClient.h"

#include "../email/EmailAccount.h"
#include "../email/EmailMessage.h"
#include "../email/EmailAddress.h"
#include "../network/SmtpTransport.h"


SmtpClient::SmtpClient(
            const EmailAccount& account,
            SmtpTransport& transport
        ) : account_(account), transport_(transport) {}


std::string SmtpClient::receiverList(const std::vector<EmailAddress>& tempMessage) {
    bool first = true;
    std::string result;
    for (const EmailAddress& recipient : tempMessage) {
        if (!first) {
            result += ", ";
            first = false;
        }
        result += recipient.name + " <" + recipient.address + ">";
    }
    return result;
}


SmtpData SmtpClient::buildMessage(const EmailMessage& message) {
    SmtpData temp;

    temp.messageId = message.messageId;

    temp.username = account_.username;
    temp.password = account_.password;

    temp.serverUrl = account_.smtpServer + ":" + std::to_string(account_.smtpPort);

    temp.date = message.date;

    temp.sender = account_.name.empty() ? 
        "<" + account_.emailAddress + ">" :
        account_.name + "<" + account_.emailAddress + ">";
    
    if (message.recipients.empty() && message.carbonCopy.empty() && message.blindCarbonCopy.empty()) {
        throw std::invalid_argument("No recipients");
    }

    temp.recipients = receiverList(message.recipients);
    temp.carbonCopy = receiverList(message.carbonCopy);
    temp.blindCarbonCopy = receiverList(message.blindCarbonCopy);

    // Give vector as well for curl setup
    temp.recipientsList = message.recipients;
    temp.carbonCopyList = message.carbonCopy;
    temp.blindCarbonCopyList = message.blindCarbonCopy;

    temp.subject = message.subject;
    temp.contents = message.contents;

    return temp;
}

SmtpResult SmtpClient::send(SmtpData& data, EmailAccount& account) {
    SmtpResult res = transport_.prepare(data, account);
    if (!res.success) {
        throw std::runtime_error("Failed to send data");
    }



    return res;
}