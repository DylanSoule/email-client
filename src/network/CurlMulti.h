#pragma once

#include <curl/curl.h>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

/*
RAII class to initialize and cleanup curl multi interface
- Also adds and removes easy handles for parallel performing
*/
class CurlMulti {
    public:
        /*
        Holds the message buffer and byte offset used by libcurl's upload callback.
        */
        struct Payload {
            std::string message;
            size_t bytesRead = 0;
        };

        /*
        Owns the libcurl handle, recipient list, and payload for one active transfer.
        */
        struct Transaction {
            std::uint64_t id = 0;
            CURL* easyHandle = nullptr;
            curl_slist* recipients = nullptr;
            Payload payload;

            Transaction() = default;

            ~Transaction();

            Transaction(const Transaction&) = delete;
            Transaction& operator=(const Transaction&) = delete;
            Transaction(Transaction&&) noexcept = default;
            Transaction& operator=(Transaction&&) noexcept = default;
        };

        struct TransferResult {
            bool success = false;
            std::string error;
        };

        CurlMulti();

        ~CurlMulti();

        CurlMulti(const CurlMulti&) = delete;
        CurlMulti& operator=(const CurlMulti&) = delete;

        void addHandle(CURL* easy_handle);

        void removeHandle(CURL* easy_handle);

        /*
        Takes ownership of a transaction and returns its id for later result retrieval.
        */
        std::uint64_t addTransaction(std::unique_ptr<Transaction> transaction);

        /*
        Drives active transfers until completion or a multi-interface error.
        */
        CURLcode perform(int timeoutMs = 1000);

        /*
        Returns and removes a completed transfer result, if one is available.
        */
        std::optional<TransferResult> takeResult(std::uint64_t id);

        size_t activeCount() const;

    private:
        void collectCompletedTransfers();

        CURLM* multi_;
        std::vector<std::unique_ptr<Transaction>> activeTransactions_;
        std::unordered_map<std::uint64_t, TransferResult> completedResults_;
        std::uint64_t nextId_ = 1;
};