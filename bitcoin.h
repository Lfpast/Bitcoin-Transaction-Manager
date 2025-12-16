#ifndef BITCOIN_H
#define BITCOIN_H
#include "blockchain.h"
using namespace std;

class BitcoinSystem 
{
    public:
        /**
         * @brief Destructor for BitcoinSystem. Cleans up allocated memory.
         */
        ~BitcoinSystem();

        /**
         * @brief Adds a new user to the system.
         * @param name The name of the user to add.
         */
        void addUser(const string &name);

        /**
         * @brief Retrieves a user by name.
         * @param name The name of the user to retrieve.
         * @return A pointer to the User object if found, nullptr otherwise.
         */
        User *getUser(const string &name) const;

        /**
         * @brief Adds a specified amount of Bitcoin to a user.
         * @param name The name of the user receiving the Bitcoin.
         * @param amount The amount of Bitcoin to add.
         */
        void addBitcoinToUser(const string &name, int amount) const;

        /**
         * @brief Adds a transaction to the pending transactions list.
         * @param transaction The transaction to add.
         */
        void addPendingTransaction(Transaction *transaction);

        /**
         * @brief Removes a transaction from the pending transactions list.
         * @param transaction The transaction to remove.
         */
        void removePendingTransaction(Transaction *transaction);

        /**
         * @brief Selects a pending transaction to be mined, prioritizing higher fees.
         * @return A pointer to the selected Transaction.
         */
        Transaction *selectPendingTransaction() const;

        /**
         * @brief Initiates a transaction between two users.
         * @param senderName The name of the sender.
         * @param receiverName The name of the receiver.
         * @param amount The amount to transfer.
         * @param fee The transaction fee.
         */
        void transact(const string &senderName, const string &receiverName, int amount, int fee);

        /**
         * @brief Mines a block containing pending transactions and adds it to the blockchain.
         */
        void mineBlock();

        /**
         * @brief Prints the current state of the blockchain.
         */
        void printBlockchain() const;

        /**
         * @brief Prints the list of users and their balances.
         */
        void printUsers() const;

        /**
         * @brief Prints the list of pending transactions.
         */
        void printPendingTransactions() const;

    private:
        Blockchain *blockchain = new Blockchain;
        UnspentBitcoinBatches *unspentBitcoinBatches = new UnspentBitcoinBatches;
        User **users = nullptr;
        int userCount = 0;
        Transaction **pendingTransactions = nullptr;
        int pendingTransactionCount = 0;
};

#endif
