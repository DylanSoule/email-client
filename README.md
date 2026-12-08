# Soule Mail (A Desktop Email Client)

## The Reasons Behind This Project
**This is my STEM capstone project for highschool**
- The purpose of this project is to better understand the protocols around email and what goes into it
- Improve on local folders inside of desktop email clients
- Single Database storage for easy backups and transfer


## Features
### Currently Implemented
- __SMTP protocol over TLS encryption__
    - Allows the sending of emails from one email address to another
    - Given provider server supports TLS(Transport Layer Security), SMTP will work over the encrypted connection instead of sending plaintext data
    - Any type of emails can be sent given you have the raw MIME data for the email(this can just be a typed out line or something more complicated)
        - MIME parsing and creation is not implemented
    - As of now configuration is done at runtime with entered authentication and server configurations
    - Once database and OAuth2.0 are implemented the program will be able to reference stored values in the keychain 
- __Transfers through libcurl multi interface__
    - All transfers(SMPT, IMAP, POP3) are configured using the libcurl api and sent through the multi interface
    - This allows for multiplexing concurrent transfers using non blocking sockets
    - Efficient transaction so emails can be sent at the same time that others are downloaded
### In Progress
- __IMAP protocol__
    - Allows for pulling from email server to get emails sent to you or drafts created on other clients/devices
    - Will be done through libcurl multi interface so multiple pulls can be done concurrently
    - TLS encryption when server supports it
    - Updating/Checking different email statuses
        - Read, starred, specific remote mailbox, etc.
- __Database__
    - Single sqlite database to allow for easy backups and transfer
    - While this does run the risk of corruption the pros do outweigh the cons
        - Very easy backups
        - With one transfer new client on different machine can be set up by copying over the database
            - Might still require setting up authentication in keyring but all local folders and user settings will be carried over
        - Relational database advantages and connections to prevent duplicated data
        - Sqlite protocols such as FTF5(Fast and case insensitive searching) and WAL(Concurrent reading and writing)
        - Current Schema([View in lucidchart](https://lucid.app/lucidchart/121356c4-a221-44ab-a467-cec6f9d30e72/edit?view_items=dasL8QinbL23&page=18_45&invitationId=inv_9d43c0da-2b02-4e8b-8ed4-c6d26e41f557))
        ![database schema image](./assets/Email-Schema.png)
- __MIME Parsing and Building__
    - This is the protocol that allows for complicated emails with images, html, attachments, etc.
    - Implementing using GMIME - A library specifically built to strictly follow MIME practices
    - Will allow most emails to be displayed as most currently are not very readable due to mime formatting
### Planned
- __User Interface__
    - UI currently planned to be built using qt6
    - Easy to use with browser like groups on the left side of the screen
    - Possible customizable with gtk themes
- __POP3 Protocol__
    - Different pull protocol that some email providers use, especially older ones
    - Likely one of the last things to be implemented as most email providers use smtp and imap
- __OAuth2.0__
    - Browser sign in authentication for providers like gmail or outlook that don't allow simple password authentication
    - Store credentials in keyring
- __Keyring sync__
    - Sync authentication with local keyring such as gnome keyring for better security and not storing credentials in plain text
    - Also makes them persistent over multiple runs of the program

## Code Highlights

- __The project is written in c++, this is in part to familiarize myself with the language, but also it is a very fast language similar to c, yet I can still take advantage of OOP and smart pointers__

- One of the best things c++ allows you to do is to implement RAII(Resource Acquisition Is Initialization), which essentially means that when a pointer or object goes out of scope it is unreferenced
    - This is very useful when working with c libraries such as gmime and libcurl as snipits like the one below can be used to vastly simplify cleanup
        ```c++
        #pragma once

        #include <memory>
        #include <glib-object.h>

        struct GObjectUnref
        {
            template<typename T>
            void operator()(T* ptr) const noexcept
            {
                if (ptr)
                {
                    g_object_unref(ptr);
                }
            }
        };

        template<typename T>
        using GObjectPtr = std::unique_ptr<T, GObjectUnref>;
        ```
        *This code assigns GObjects(used in GMIME) to a c++ smart pointer, with a custom destructor, allowing me to assign GObjects using GObjectPtr so they automatically clean up when out of scope*
    - Structs like this or classes with constructor and destructor functions are one of the main advantages of using c++ and are used all over in my program
        - Another example in this program libcurl global operation class
            ```c++
            #pragma once

            class CurlGlobal {
                /*
                RAII class that takes care of setting up and destruction curl global on program init and destruction
                */
                public:
                    CurlGlobal();

                    ~CurlGlobal();

                    CurlGlobal(const CurlGlobal&) = delete;
                    CurlGlobal& operator=(const CurlGlobal&) = delete;
            };
            ```
            ```c++
            #include <curl/curl.h>
            #include <stdexcept>

            #include "CurlGlobal.h"

            CurlGlobal::CurlGlobal(){
                CURLcode result = curl_global_init(CURL_GLOBAL_ALL);
                if (result != CURLE_OK) {
                    throw std::runtime_error("Failed to init libcurl");
                }
            }

            CurlGlobal::~CurlGlobal(){
                curl_global_cleanup();
            }
            ```
            *Ensures that libcurl is globally created correctly and cleaned up correctly to prevent memory leaks or other undefined behavior*
## Using Soule Mail Yourself
__As of now Soule Mail is largely not functional, however if you want to test out the functionality as of now directions are below__
### Libraries needed
In order to compile and run the program in its current state you need:
- Compiling tools
    - cmake
    - pkg-config
    - gcc
    - ninja
    - ccache
- Program libraries
    - curl (provides libcurl api)
    - boost
    - If testing mime implementation(Required to compile the program anyway unless you want to edit CMakeLists)
        - gmime3.0
        - sysprof
        - glib
- If you happen to be using nix as your package manager there is a flake.nix in which case just cd into the project environment and run
    ```bash
    nix develop
    ```
    to install all required packages in a development shell

### Compiling and running
To compile the project, first create your build directory for cmake, ensure you are in the parent directory(Where CMakeLists.txt resides)
```bash
cmake -S . -B build
```
Or create the directory first
```bash
mkdir build
cd build
cmake ..
```
And then compile the program from the parent directory
```bash
cmake --build build
```
You are then able to run the program
```bash
./build/email-client
```

## Research and References
To begin learning c++ at the beginning of my project I used [this tutorial](https://www.w3schools.com/cpp/)

Once I had a knowledge of c++ syntax and conventions I began to write out program and when needed referenced library docs
- [libcurl docs](https://curl.se/libcurl/c/)
    - [Especially the easy interface and all its options](https://curl.se/libcurl/c/curl_easy_setopt.html)
- [GMIME docs](https://lazka.github.io/pgi-docs/GMime-3.0/index.html)