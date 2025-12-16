#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H
#include "transaction.h"
using namespace std;

class TransactionNode 
{
    public:
        /**
         * @brief Destructor for TransactionNode.
         */
        ~TransactionNode();
        const Transaction *transaction;
        TransactionNode *next;
};

class Block 
{
    public:
        /**
         * @brief Destructor for Block.
         */
        ~Block();

        /**
         * @brief Adds a transaction to the block.
         * @param transaction The transaction to add.
         */
        void addTransaction(const Transaction *transaction);

        /**
         * @brief Gets the head of the transaction list in this block.
         * @return A pointer to the first TransactionNode.
         */
        TransactionNode *getHead() const;
        Block *next = nullptr;

    private:
        TransactionNode *head = nullptr;
};

class Blockchain 
{
    public:
        /**
         * @brief Destructor for Blockchain.
         */
        ~Blockchain();

        /**
         * @brief Adds a block to the blockchain.
         * @param block The block to add.
         */
        void addBlock(Block *block);

        /**
         * @brief Gets the head (first block) of the blockchain.
         * @return A pointer to the first Block.
         */
        Block *getHead() const;

        /**
         * @brief Gets the tail (last block) of the blockchain.
         * @return A pointer to the last Block.
         */
        Block *getTail() const;

        /**
         * @brief Gets the length of the blockchain.
         * @return The number of blocks in the chain.
         */
        int getLength() const;

    private:
        Block *head = nullptr;
        Block *tail = nullptr;
        int length = 0;
};

#endif
