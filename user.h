#ifndef USER_H
#define USER_H
#include "transaction.h"
using namespace std;

class BitcoinBatch;

class User 
{
    public:
        /**
         * @brief Constructs a User.
         * @param name The name of the user.
         */
        explicit User(const string &name);

        /**
         * @brief Destructor for User.
         */
        ~User();

        /**
         * @brief Gets the user's balance.
         * @return The total amount of Bitcoin owned by the user.
         */
        int getBalance() const;

        /**
         * @brief Adds a Bitcoin batch to the user's wallet.
         * @param batch The batch to add.
         */
        void addBitcoinBatch(const BitcoinBatch *batch);

        /**
         * @brief Removes a Bitcoin batch from the user's wallet (spends it).
         * @param batch The batch to remove.
         */
        void spend(const BitcoinBatch *batch);

        /**
         * @brief Gets the user's name.
         * @return The name of the user.
         */
        string getName() const;

        /**
         * @brief Gets the user's Bitcoin batches.
         * @return Pointer to the array of BitcoinBatches.
         */
        const BitcoinBatch **getBitcoinBatches() const;

        /**
         * @brief Gets the count of Bitcoin batches owned by the user.
         * @return The number of batches.
         */
        int getBitcoinBatchCount() const;

    private:
        const string name;
        const BitcoinBatch **bitcoinBatches;
        int bitcoinBatchCount;
};

#endif
