#include "user.h"
using namespace std;

User::User(const string &name) : name(name)
{
    bitcoinBatches = nullptr;
    bitcoinBatchCount = 0;
}

User::~User()
{
    for (int i = 0; i < bitcoinBatchCount; ++i)
        delete bitcoinBatches[i];

    if (bitcoinBatchCount)
        delete[] bitcoinBatches;
    bitcoinBatches = nullptr;
}

int User::getBalance() const
{
    int total{0};
    for (int i = 0; i < bitcoinBatchCount; ++i)
        total += bitcoinBatches[i]->amount;

    return total;
}

void User::addBitcoinBatch(const BitcoinBatch *batch)
{
    const BitcoinBatch **temp{bitcoinBatches};
    bitcoinBatches = new const BitcoinBatch *[++bitcoinBatchCount];
    bitcoinBatches[bitcoinBatchCount - 1] = batch;
    for (int i = 0; i < bitcoinBatchCount - 1; ++i)
        bitcoinBatches[i] = temp[i];

    if (bitcoinBatchCount - 1)
        delete[] temp;
    temp = nullptr;
}

void User::spend(const BitcoinBatch *batch)
{
    for (int i = 0; i < bitcoinBatchCount; ++i)
    {
        if (bitcoinBatches[i] == batch)
        {
            const BitcoinBatch **temp{bitcoinBatches};
            if (--bitcoinBatchCount)
                bitcoinBatches = new const BitcoinBatch *[bitcoinBatchCount];
            else
                bitcoinBatches = nullptr;

            for (int j = 0; j < i; ++j)
                bitcoinBatches[j] = temp[j];

            for (; i < bitcoinBatchCount; ++i)
                bitcoinBatches[i] = temp[i + 1];

            delete[] temp;
            temp = nullptr;
            return;
        }
    }
}

string User::getName() const { return name; }
const BitcoinBatch **User::getBitcoinBatches() const { return bitcoinBatches; }
int User::getBitcoinBatchCount() const { return bitcoinBatchCount; }
