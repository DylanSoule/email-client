#include <iostream>
#include <vector>
#include <algorithm>
#include <cctype>
#include <string>
#include <boost/algorithm/string/join.hpp>

#include "email/EmailAccount.h"
#include "email/EmailAddress.h"
#include "email/EmailMessage.h"

#include "transfer/SmtpClient.h"

#include "network/CurlGlobal.h"
#include "network/CurlMulti.h"
#include "network/CurlSmtpTransport.h"

/*
Runs the interactive command-line flow for composing and sending an email.
*/
int main() {
    CurlGlobal globalIface;
    CurlMulti multiIface;

    std::cout << "Enter your email below" << "\n"
    << "    Please first ensure email has simple password authentication\n"
    << "    Some will allow you to generate an app password instead to use\n";
    std::string email;
    std::getline(std::cin, email);
    
    std::cout << "\nEnter your name\n";
    std::string name;
    std::getline(std::cin, name);

    std::cout << "\nEnter app password\n";
    std::string appPsswd;
    std::getline(std::cin, appPsswd);

    std::cout << "\nEnter smtp server(eg smtp.mail.me.com for apple)\n";
    std::string smtpServer;
    std::getline(std::cin, smtpServer);

    std::cout << "\nEnter smtp server port(eg icloud port is 587 for tls)\n";
    std::string smtpPort;
    std::getline(std::cin, smtpPort);
    u_int16_t smtpPortI = std::stoi(smtpPort);

    std::vector<EmailAddress> to;
    std::vector<EmailAddress> cc;
    std::vector<EmailAddress> bcc;

    int iter = 1;
    bool another_recipient = false;

    do {
        another_recipient = false;
        EmailAddress addr;
        std::cout << "\n\nWho would you like to send an email too?(email address)\n";
        std::string email;
        std::getline(std::cin, email);
        addr.address = email;

        std::cout << "\nWhat is their name? If you do not know press enter\n";
        std::string name;
        std::getline(std::cin, name);
        if (!name.empty()) {
            addr.name = name;
        }

        std::cout << "\nIs this person a normal recipient(1), cc(2), or bcc(3)\n(1,2,3) ";
        std::string eType;
        std::getline(std::cin, eType);
        if (eType == "1") {
            to.push_back(addr);
        } else if (eType == "2") {
            cc.push_back(addr);
        } else if (eType == "3") {
            bcc.push_back(addr);
        } else {
            std::cout << "\nEnsure you just entered 1, 2, or 3\n";
            another_recipient = true;
            continue;
        }

        std::cout << "\nDo you want to add another recipient?(y, n)\n";
        std::string repeat;
        std::getline(std::cin, repeat);
        std::transform(repeat.begin(), repeat.end(), repeat.begin(),
               [](unsigned char c) { return std::tolower(c); });
        if (repeat == "y") {
            another_recipient = true;
        }

    } while (another_recipient);

    std::cout << "\n\nPlease type your subject line\n";
    std::string subject;
    std::getline(std::cin, subject);


    std::cout << "\nNow type out your message, in order to end the message type 'QUIT' and press enter"
    << "\nQUIT will not be included in your email\n\n";
    std::string line;
    std::vector<std::string> mContents;
    /*
    Collect message lines until the user enters the terminator; do not include it in the body.
    */
    while (std::getline(std::cin, line)) {
        if (line == "QUIT") 
            break;
        mContents.push_back(line);
    }
    std::string mFull = boost::algorithm::join(mContents, "\n");

    EmailAccount user = {
        .id = "1",
        .emailAddress = email,
        .name = name,
        .username = email,
        .password = appPsswd,
        .loginMethod = EmailAccount::LoginMethod::simple,
        .smtpServer = smtpServer,
        .smtpPort = smtpPortI
    };

    // std::cout << email << "\n"
    // << name << "\n"
    // << appPsswd << "\n"
    // << smtpServer << "\n"
    // << smtpPortI << "\n\n";

    EmailMessage message = constructMessage(
        1,
        user,
        EmailMessage::State::sent,
        std::nullopt,
        to,
        cc,
        bcc,
        subject,
        mFull
    );

    // std::cout << subject << "\n\n" << mFull << "\n\n";

    // std::cout << message.messageId << "\n";

    CurlSmtpTransport transport(multiIface);

    SmtpClient client(user, transport);

    SmtpData send_data = client.buildMessage(message);

    SmtpResult res = client.send(send_data, user);

    CURLcode final_res = multiIface.perform();

    if (!final_res == CURLM_OK) {
        std::cout << "libcurl error";
        return 1;
    }

    return 0;
}