#include <iostream>
#include "bitcoin.h"
using namespace std;

BitcoinSystem::~BitcoinSystem()
{
    delete blockchain;
    delete unspentBitcoinBatches;
    for (int i = 0; i < userCount; ++i)
        delete users[i];

    delete[] users;
    for (int i = 0; i < pendingTransactionCount; ++i)
        delete pendingTransactions[i];

    delete[] pendingTransactions;
}

void BitcoinSystem::addUser(const string &name)
{
    User **temp{users};
    users = new User *[++userCount];
    users[userCount - 1] = new User(name);
    for (int i = 0; i < userCount - 1; ++i)
        users[i] = temp[i];

    if (userCount - 1)
        delete[] temp;
    temp = nullptr;
}

User *BitcoinSystem::getUser(const string &name) const
{
    for (int i = 0; i < userCount; ++i)
        if (users[i]->getName() == name)
            return users[i];

    return nullptr;
}

void BitcoinSystem::addBitcoinToUser(const string &name, const int amount) const
{
    User *targetUser{getUser(name)};
    if (targetUser)
    {
        BitcoinBatch *revenue{new BitcoinBatch(targetUser, amount)};
        targetUser->addBitcoinBatch(revenue);
        unspentBitcoinBatches->addBatch(revenue);
    }
    else
        cout << "User not found" << endl;
}

void BitcoinSystem::addPendingTransaction(Transaction *transaction)
{
    Transaction **temp{pendingTransactions};
    pendingTransactions = new Transaction *[++pendingTransactionCount];
    pendingTransactions[pendingTransactionCount - 1] = transaction;
    for (int i = 0; i < pendingTransactionCount - 1; ++i)
        pendingTransactions[i] = temp[i];

    if (pendingTransactionCount - 1)
        delete[] temp;
    temp = nullptr;
}

void BitcoinSystem::removePendingTransaction(Transaction *transaction)
{
    transaction->pending = false;
    for (int i = 0; i < pendingTransactionCount; ++i)
    {
        if (pendingTransactions[i] == transaction)
        {
            Transaction **temp{pendingTransactions};
            if (--pendingTransactionCount)
                pendingTransactions = new Transaction *[pendingTransactionCount];
            else
                pendingTransactions = nullptr;

            for (int j = 0; j < i; ++j)
                pendingTransactions[j] = temp[j];

            for (; i < pendingTransactionCount; ++i)
                pendingTransactions[i] = temp[i + 1];

            delete[] temp;
            temp = nullptr;
            return;
        }
    }
}

Transaction *BitcoinSystem::selectPendingTransaction() const
{
    if (pendingTransactionCount)
    {
        Transaction **temp{new Transaction *[pendingTransactionCount]};
        for (int i = 0; i < pendingTransactionCount; ++i)
            temp[i] = pendingTransactions[i];

        for (int i = 1; i < pendingTransactionCount; ++i)
        {
            int j{i - 1};
            while (j >= 0 && temp[j]->getFee() > temp[j + 1]->getFee())
            {
                Transaction *mid = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = mid;
                j--;
            }
        }

        Transaction *result = temp[pendingTransactionCount - 1];
        delete[] temp;
        temp = nullptr;
        return result;
    }
    else
        return nullptr;
}

void BitcoinSystem::transact(const string &senderName, const string &receiverName, const int amount, const int fee)
{
    User *sender{getUser(senderName)}, *receiver{getUser(receiverName)};
    if (sender && receiver)
    {
        const BitcoinBatch **spentBatches{new const BitcoinBatch *[sender->getBitcoinBatchCount()]};
        for (int i = 0; i < sender->getBitcoinBatchCount(); ++i)
            spentBatches[i] = nullptr;

        int spentBatchCount{0}, change{unspentBitcoinBatches->spend(sender, amount + fee, spentBatches, spentBatchCount)};
        if (change != -1)
        {
            const BitcoinBatch *senderBatch{new BitcoinBatch(sender, change)}, *receiverBatch{new BitcoinBatch(receiver, amount)};
            Transaction *transaction{new Transaction(senderName, receiverName, spentBatches, spentBatchCount, receiverBatch, senderBatch)};
            addPendingTransaction(transaction);
            cout << "Transaction added to pending transactions" << endl;
        }
        else
        {
            cout << "Insufficient unspent bitcoin batches" << endl;
            delete[] spentBatches;
            spentBatches = nullptr;
        }
    }
    else
        cout << "User not found" << endl;
}

void BitcoinSystem::mineBlock() // Checked!
{
    if (pendingTransactionCount
    {
        Block *block{new Block};
        Transaction *Temp{nullptr};
        if (pendingTransactionCount >= 3)
        {
            for (int i = 0; i < 3; ++i)
            {
                Temp = selectPendingTransaction();
                block->addTransaction(Temp);
                removePendingTransaction(Temp);
            }
        }
        else
        {
            int number{pendingTransactionCount};
            for (int i = 0; i < number; ++i)
            {
                Temp = selectPendingTransaction();
                block->addTransaction(Temp);
                removePendingTransaction(Temp);
            }
        }

        blockchain->addBlock(block);
        TransactionNode *temp{block->getHead()};
        while (temp)
        {
            User *sender{getUser(temp->transaction->getSender())}, *receiver{getUser(temp->transaction->getReceiver())};
            for (int i = 0; i < temp->transaction->getInputCount(); ++i)
                sender->spend(temp->transaction->getInputs()[i]);

            // edited here
            sender->addBitcoinBatch(temp->transaction->getOutputForSender());
            sender->addBitcoinBatch(temp->transaction->getOutputForSender());
            receiver->addBitcoinBatch(temp->transaction->getOutputForReceiver());
            unspentBitcoinBatches->addBatch(temp->transaction->getOutputForSender());
            unspentBitcoinBatches->addBatch(temp->transaction->getOutputForReceiver());
            temp = temp->next;
        cout << "Block mined" << endl;
    }
    else
        cout << "No pending transactions" << endl;
}

void BitcoinSystem::printUsers() const
{
    cout << "------------ Users ------------" << endl;
    for (int i = 0; i < userCount; i++)
    {
        cout << "User: " << users[i]->getName() << "\t";
        cout << "Balance: " << users[i]->getBalance() << endl;
    }
    cout << "-------------------------------" << endl;
}

void BitcoinSystem::printBlockchain() const
{
    cout << "------------ Blockchain ------------" << endl;
    cout << "Blockchain length: " << blockchain->getLength() << endl;
    Block *current = blockchain->getHead();
    while (current != nullptr)
    {
        cout << "Block" << endl;
        TransactionNode *transactionNode = current->getHead();
        while (transactionNode != nullptr)
        {
            const Transaction *transaction = transactionNode->transaction;
            cout << "Transaction from " << transaction->getSender() << " to " << transaction->getReceiver() << endl;
            for (int i = 0; i < transaction->getInputCount(); i++)
                cout << "Input " << i << ": " << transaction->getInputs()[i]->owner->getName() << " " << transaction->getInputs()[i]->amount << endl;

            cout << "Output " << 0 << ": " << transaction->getOutputForReceiver()->owner->getName() << " " << transaction->getOutputForReceiver()->amount << endl;
            cout << "Output " << 1 << ": " << transaction->getOutputForSender()->owner->getName() << " " << transaction->getOutputForSender()->amount << endl;
            transactionNode = transactionNode->next;
        }
        current = current->next;
    }
    cout << "-----------------------------------" << endl;
}

void BitcoinSystem::printPendingTransactions() const
{
    cout << "------------ Pending Transactions ------------" << endl;
    for (int i = 0; i < pendingTransactionCount; i++)
    {
        const Transaction *transaction = pendingTransactions[i];
        cout << "Transaction from " << transaction->getSender() << " to " << transaction->getReceiver() << endl;
        for (int j = 0; j < transaction->getInputCount(); j++)
            cout << "Input " << j << ": " << transaction->getInputs()[j]->owner->getName() << " "
                 << transaction->getInputs()[j]->amount << endl;

        cout << "Output " << 0 << ": " << transaction->getOutputForReceiver()->owner->getName() << " " << transaction->getOutputForReceiver()->amount << endl;
        cout << "Output " << 1 << ": " << transaction->getOutputForSender()->owner->getName() << " " << transaction->getOutputForSender()->amount << endl;
    }
    cout << "---------------------------------------------" << endl;
}
