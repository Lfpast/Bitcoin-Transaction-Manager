#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <string>
#include "user.h"
#include <iostream>
using namespace std;

class User;

class BitcoinBatch 
{
    public:
        /**
         * @brief Constructs a BitcoinBatch.
         * @param owner The user who owns this batch.
         * @param amount The amount of Bitcoin in this batch.
         */
        BitcoinBatch(User *owner, int amount);
        User *const owner;
        const int amount;
};

class Transaction 
{
    public:
        /**
         * @brief Constructs a Transaction.
         * @param sender The name of the sender.
         * @param receiver The name of the receiver.
         * @param inputs Array of input BitcoinBatches.
         * @param inputCount Number of input batches.
         * @param outputForReceiver The output batch for the receiver.
         * @param outputForSender The output batch (change) for the sender.
         */
        Transaction(const string &sender, const string &receiver, const BitcoinBatch **inputs,
                    int inputCount, const BitcoinBatch *outputForReceiver, const BitcoinBatch *outputForSender);
        
        /**
         * @brief Destructor for Transaction.
         */
        ~Transaction();

        /**
         * @brief Calculates the transaction fee.
         * @return The fee amount.
         */
        int getFee() const;

        /**
         * @brief Gets the sender's name.
         * @return The sender's name.
         */
        string getSender() const;

        /**
         * @brief Gets the receiver's name.
         * @return The receiver's name.
         */
        string getReceiver() const;

        /**
         * @brief Gets the input batches.
         * @return Pointer to the array of input BitcoinBatches.
         */
        const BitcoinBatch **getInputs() const;

        /**
         * @brief Gets the number of input batches.
         * @return The count of input batches.
         */
        int getInputCount() const;

        /**
         * @brief Gets the output batch for the receiver.
         * @return Pointer to the receiver's output BitcoinBatch.
         */
        const BitcoinBatch *getOutputForReceiver() const;

        /**
         * @brief Gets the output batch for the sender.
         * @return Pointer to the sender's output BitcoinBatch.
         */
        const BitcoinBatch *getOutputForSender() const;
        bool pending = true;

    private:
        const string sender;
        const string receiver;
        const BitcoinBatch **const inputs;
        const int inputCount;
        const BitcoinBatch *const outputForReceiver;
        const BitcoinBatch *const outputForSender;
};

class UnspentBitcoinBatches 
{
    public:
        /**
         * @brief Destructor for UnspentBitcoinBatches.
         */
        ~UnspentBitcoinBatches();

        /**
         * @brief Checks if a batch is spent.
         * @param batch The batch to check.
         * @return True if the batch is spent (not in the unspent list), false otherwise.
         */
        bool isSpent(const BitcoinBatch *batch) const;

        /**
         * @brief Adds a batch to the unspent list.
         * @param batch The batch to add.
         */
        void addBatch(const BitcoinBatch *batch);

        /**
         * @brief Marks a batch as spent (removes it from the unspent list).
         * @param batch The batch to spend.
         */
        void spendBatch(const BitcoinBatch *batch);

        /**
         * @brief Selects batches to spend for a transaction.
         * @param user The user spending the Bitcoin.
         * @param amount The amount to spend.
         * @param spentBatches Array to store the selected batches.
         * @param spentBatchCount Reference to store the count of selected batches.
         * @return The change amount if successful, -1 if insufficient funds.
         */
        int spend(const User *user, int amount, const BitcoinBatch **spentBatches, int &spentBatchCount);

    private:
        const BitcoinBatch **unspentBitcoinBatches = nullptr;
        int unspentBitcoinBatchesCount = 0;
};

#endif
