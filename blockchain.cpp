#include "blockchain.h"
using namespace std;

TransactionNode::~TransactionNode()
{
    if (next)
        delete next;
    next = nullptr;
    delete transaction;
}

Block::~Block()
{
    if (next)
        delete next;
    next = nullptr;
    delete head;
}

void Block::addTransaction(const Transaction *transaction)
{
    TransactionNode *node{new TransactionNode};
    node->transaction = transaction;
    node->next = nullptr;
    TransactionNode *temp{head};
    if (temp)
    {
        while (temp->next)
            temp = temp->next;
        temp->next = node;
    }
    else
        head = node;
}

Blockchain::~Blockchain()
{
    delete head;
    head = tail = nullptr;
}

void Blockchain::addBlock(Block *block)
{
    Block *temp{head};
    if (temp)
    {
        while (temp->next)
            temp = temp->next;
        temp->next = tail = block;
    }
    else
        head = tail = block;

    length++;
}

TransactionNode *Block::getHead() const { return head; }
Block *Blockchain::getHead() const { return head; }
Block *Blockchain::getTail() const { return tail; }
int Blockchain::getLength() const { return length; }
