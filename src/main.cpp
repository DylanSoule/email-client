#include <iostream>

#include "email/EmailAccount.h"
#include "email/EmailAddress.h"
#include "email/EmailMessage.h"

#include "transfer/SmtpClient.h"

#include "network/CurlGlobal.h"
#include "network/CurlMulti.h"
#include "network/CurlSmtpTransport.h"

int main() {
    CurlGlobal globalIface;
    CurlMulti multiIface;

    std::cout << "Enter your email below" << "\n"
    << "    Please first ensure email has simple password authentication\n"
    << "    Some will allow you to generate an app password instead to use\n";
    std::string email;
    std::getline(std::cin, email);
    
    std::cout << "Enter your name\n";
    std::string name;
    std::getline(std::cin, name);

    std::cout << "Enter app password\n";
    std::string appPsswd;
    std::getline(std::cin, appPsswd);

    std::cout << "Enter smtp server(eg smtp.mail.me.com for apple)\n";
    std::string smtpServer;
    std::getline(std::cin, smtpServer);

    std::cout << "Enter smtp server port(eg icloud port is 587 for tls)\n";
    std::string smtpPort;
    std::getline(std::cin, smtpPort);

    EmailAccount dylan = {
        .id = "1",
        .emailAddress = "dylan.soule@icloud.com",
        .name = "Dylan Soule",
        .username = "dylan.soule@icloud.com",
        .password = appPsswd,
        .loginMethod = EmailAccount::LoginMethod::simple,
        .smtpServer = "smtp.mail.me.com",
        .smtpPort = 587
    };

    // EmailAddress sendAddr1 = {
    //     .name = "Dylan Soule",
    //     .address = "dylan.soule@icloud.com"
    // };
    // EmailAddress sendAddr2 = {
    //     .name = "Dylan Soule",
    //     .address = "2141247@gmail.com"
    // };
    // EmailAddress sendAddr3 = {
    //     .name = "Owen Van Westenburg",
    //     .address = "owenvanwestenburg@gmail.com"
    // };
    // EmailAddress sendAddr4 = {
    //     .name = "Lucca Townsend",
    //     .address = "luccatownsend@icloud.com"
    // };
    // EmailAddress sendAddr5 = {
    //     .name = "Brennon Hill",
    //     .address = "brennon.hill@gmail.com"
    // };

    // EmailMessage message = constructMessage(
    //     1,
    //     dylan,
    //     EmailMessage::State::sent,
    //     std::nullopt,
    //     std::vector<EmailAddress>{sendAddr3, sendAddr4},
    //     std::vector<EmailAddress>{sendAddr1},
    //     std::vector<EmailAddress>{sendAddr4},
    //     "Test message 1",
    //     "Do you know the unladen speed of a swallow"
    // );

    CurlSmtpTransport transport(multiIface);

    SmtpClient client(dylan, transport);

    return 0;
}