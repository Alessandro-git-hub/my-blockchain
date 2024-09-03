#ifndef BLOCKCHAIN_STORAGE_H
#define BLOCKCHAIN_STORAGE_H

#include "my_blockchain.h"

void save_blockchain(blockchain *blockchain, const char *filename);
blockchain *load_blockchain(const char *filename);

#endif // BLOCKCHAIN_STORAGE_H
