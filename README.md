# Bitcoin Simulation Project

This project is a simplified C++ simulation of a Bitcoin-like cryptocurrency system. It demonstrates core concepts such as users, transactions, blocks, and a blockchain.

## Features

- **Users**: Create users with wallets to hold Bitcoin batches.
- **Transactions**: Users can send Bitcoin to each other. Transactions include inputs (spent batches) and outputs (new batches for receiver and change for sender).
- **Blockchain**: Transactions are grouped into blocks and added to a blockchain.
- **Mining**: Pending transactions are selected (prioritizing fees) and mined into new blocks.
- **UTXO Model**: The system uses an Unspent Transaction Output (UTXO) model to track ownership.

## Project Structure

- `bitcoin.h/cpp`: Main system class `BitcoinSystem` managing the overall state.
- `blockchain.h/cpp`: Classes for `Block` and `Blockchain`.
- `transaction.h/cpp`: Classes for `Transaction`, `BitcoinBatch`, and `UnspentBitcoinBatches`.
- `user.h/cpp`: `User` class representing a participant in the network.
- `main.cpp`: Main entry point for the application.
- `main_test.cpp`: Test suite for the application.

## Building the Project

This project uses a `Makefile` for compilation.

### Prerequisites

- A C++ compiler supporting C++11 (e.g., g++).
- Make tool.

### Compilation

To build the main application:

```bash
make
```

To build the test application:

```bash
make test
```

To clean up build artifacts:

```bash
make clean
```

## Running the Application

After building, you can run the executable:

On Linux/macOS:
```bash
./program
```

On Windows:
```bash
program.exe
```

## Usage

The `main.cpp` file contains the logic for running the simulation. You can modify it to create different scenarios. The system supports:
1. Adding users.
2. Adding initial Bitcoin to users.
3. Creating transactions between users.
4. Mining blocks to process pending transactions.
5. Printing the state of users, the blockchain, and pending transactions.

## License

This project is for educational purposes.
