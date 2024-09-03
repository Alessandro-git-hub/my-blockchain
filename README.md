# Welcome to My Blockchain
***

## Task
The task was to build a basic blockchain system where users can manage nodes and blocks. The challenge was to ensure that blocks are consistently synchronized across all nodes in the blockchain, handle edge cases like removing blocks or nodes, and provide a command-line interface for users to interact with the blockchain.

## Description
The problem was solved by creating a modular C application that divides the blockchain functionality into manageable components. Each component, such as adding nodes, adding blocks, removing blocks, and synchronizing the blockchain, was implemented in separate C files. The main program ties these components together, providing a clean and intuitive interface for interacting with the blockchain. The project supports basic operations like adding, removing, and listing nodes and blocks, and saving/loading the blockchain state from a file.

## Installation
Compile the project using the make command "make". This will compile the necessary files and produce an executable called my_blockchain.

If you need to clean and recompile the project, you can use "make re".


## Usage
Once the project is compiled, you can start using the blockchain by running the following command: ./my_blockchain

You can interact with the blockchain using the following commands:

Add Node: add node <node_id> - Adds a new node to the blockchain.
Add Block: add block <block_id> <node_id> - Adds a block to a specific node or all nodes if node_id is *.
Remove Node: rm node <node_id> - Removes a node from the blockchain.
Remove Block: rm block <block_id> <node_id> - Removes a block from a specific node.
List Nodes: ls or ls -l - Lists all nodes in the blockchain, with detailed block information if -l is specified.
Synchronize Blockchain: sync - Synchronizes blocks across all nodes.
Exit: exit - Saves the blockchain state and exits the program.

### The Core Team
Artem & Alessandro

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
