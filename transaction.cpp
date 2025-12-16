#include "transaction.h"
using namespace std;

BitcoinBatch::BitcoinBatch(User *owner, const int amount) : owner(owner), amount(amount) {}

Transaction::Transaction(const string &sender, const string &receiver, const BitcoinBatch **inputs,
                         const int inputCount, const BitcoinBatch *outputForReceiver, const BitcoinBatch *outputForSender) : sender(sender), receiver(receiver), inputs(inputs), inputCount(inputCount),
                                                                                                                             outputForReceiver(outputForReceiver), outputForSender(outputForSender) {}

Transaction::~Transaction()
{
    if (pending)
    {
        delete outputForReceiver;
        delete outputForSender;
    }
    else
        for (int i = 0; i < inputCount; ++i)
            delete inputs[i];

    delete[] inputs;
}

int Transaction::getFee() const
{
    int inputTotal{0}, outputTotal{outputForReceiver->amount + outputForSender->amount};
    for (int i = 0; i < inputCount; ++i)
        inputTotal += inputs[i]->amount;

    return inputTotal - outputTotal;
}

UnspentBitcoinBatches::~UnspentBitcoinBatches()
{
    if (unspentBitcoinBatchesCount)
        delete[] unspentBitcoinBatches;
}

bool UnspentBitcoinBatches::isSpent(const BitcoinBatch *batch) const
{
    for (int i = 0; i < unspentBitcoinBatchesCount; ++i)
        if (unspentBitcoinBatches[i] == batch)
            return false;

    return true;
}

void UnspentBitcoinBatches::addBatch(const BitcoinBatch *batch)
{
    const BitcoinBatch **temp{unspentBitcoinBatches};
    unspentBitcoinBatches = new const BitcoinBatch *[++unspentBitcoinBatchesCount];
    unspentBitcoinBatches[unspentBitcoinBatchesCount - 1] = batch;
    for (int i = 0; i < unspentBitcoinBatchesCount - 1; ++i)
        unspentBitcoinBatches[i] = temp[i];

    if (unspentBitcoinBatchesCount - 1)
        delete[] temp;
    temp = nullptr;
}

void UnspentBitcoinBatches::spendBatch(const BitcoinBatch *batch)
{
    if (!isSpent(batch))
    {
        const BitcoinBatch **temp{unspentBitcoinBatches};
        if (--unspentBitcoinBatchesCount)
            unspentBitcoinBatches = new const BitcoinBatch *[unspentBitcoinBatchesCount];
        else
            unspentBitcoinBatches = nullptr;

        for (int i = 0; i < unspentBitcoinBatchesCount + 1; ++i)
        {
            if (batch == temp[i])
            {
                for (; i < unspentBitcoinBatchesCount; ++i)
                    unspentBitcoinBatches[i] = temp[i + 1];

                delete[] temp;
                temp = nullptr;
                return;
            }

            unspentBitcoinBatches[i] = temp[i];
        }
    }
}

int UnspentBitcoinBatches::spend(const User *user, const int amount, const BitcoinBatch **spentBatches, int &spentBatchCount)
{
    int total{0}, bitcoinBatchCount{user->getBitcoinBatchCount()};
    const BitcoinBatch **bitcoinBatches{user->getBitcoinBatches()};
    for (int i = 0; i < bitcoinBatchCount; ++i)
        if (!isSpent(bitcoinBatches[i]))
            total += bitcoinBatches[i]->amount;

    if (total >= amount)
    {
        total = 0;
        for (int i = 0; i < bitcoinBatchCount; ++i)
        {
            if (!isSpent(bitcoinBatches[i]))
            {
                total += bitcoinBatches[i]->amount;
                spentBatches[spentBatchCount++] = bitcoinBatches[i];
                spendBatch(bitcoinBatches[i]);
            }

            if (total >= amount)
                return total - amount;
        }
    }

    return -1;
}

string Transaction::getSender() const { return sender; }
string Transaction::getReceiver() const { return receiver; }
const BitcoinBatch **Transaction::getInputs() const { return inputs; }
int Transaction::getInputCount() const { return inputCount; }
const BitcoinBatch *Transaction::getOutputForReceiver() const { return outputForReceiver; }
const BitcoinBatch *Transaction::getOutputForSender() const { return outputForSender; }
