
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;

struct Voter {
    int voter_id;
    string name;
    bool has_voted;
};

struct Candidate {
    int candidate_id;
    string name;
};

struct Block {
    int index;
    string transaction;
    string previousHash;
    string hash;
};

vector<Voter> voters;
vector<Candidate> candidates;
vector<Block> blockchain;

// Generate a simple hash
string calculateHash(int index, string data, string previousHash) {
    string text = to_string(index) + data + previousHash;
    unsigned long long hash = 14695981039346656037ULL;

    for (char c : text) {
        hash ^= (unsigned char)c;
        hash *= 1099511628211ULL;
    }

    stringstream ss;
    ss << hex << hash;
    return ss.str();
}

// Read number safely
int readNumber(string message) {
    int number;

    while (true) {
        cout << message;

        if (cin >> number) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }

        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Add Candidate
void addCandidate() {
    int id = readNumber("Enter Candidate ID: ");

    for (auto c : candidates) {
        if (c.candidate_id == id) {
            cout << "Candidate ID already exists!\n";
            return;
        }
    }

    Candidate c;
    c.candidate_id = id;

    cout << "Enter Candidate Name: ";
    getline(cin, c.name);

    if (c.name.empty()) {
        cout << "Name cannot be empty!\n";
        return;
    }

    candidates.push_back(c);
    cout << "Candidate added successfully!\n";
}

// Add Voter
void addVoter() {
    int id = readNumber("Enter Voter ID: ");

    for (auto v : voters) {
        if (v.voter_id == id) {
            cout << "Voter ID already exists!\n";
            return;
        }
    }

    Voter v;
    v.voter_id = id;

    cout << "Enter Voter Name: ";
    getline(cin, v.name);

    if (v.name.empty()) {
        cout << "Name cannot be empty!\n";
        return;
    }

    v.has_voted = false;
    voters.push_back(v);

    cout << "Voter added successfully!\n";
}

// Cast Vote
void castVote() {
    int voterID = readNumber("Enter Voter ID: ");

    int voterIndex = -1;

    for (int i = 0; i < voters.size(); i++) {
        if (voters[i].voter_id == voterID) {
            voterIndex = i;
            break;
        }
    }

    if (voterIndex == -1) {
        cout << "Voter not found!\n";
        return;
    }

    if (voters[voterIndex].has_voted) {
        cout << "You have already voted!\n";
        return;
    }

    if (candidates.empty()) {
        cout << "No candidates available!\n";
        return;
    }

    cout << "\nAvailable Candidates:\n";

    for (auto c : candidates) {
        cout << c.candidate_id << ". " << c.name << endl;
    }

    int candidateID = readNumber("Enter Candidate ID: ");

    string candidateName = "";

    for (auto c : candidates) {
        if (c.candidate_id == candidateID) {
            candidateName = c.name;
            break;
        }
    }

    if (candidateName == "") {
        cout << "Candidate not found!\n";
        return;
    }

    voters[voterIndex].has_voted = true;

    string transaction = "Voter " + to_string(voterID) +
                         " voted for " + candidateName;

    Block b;
    b.index = blockchain.size();
    b.transaction = transaction;
    b.previousHash = blockchain.back().hash;
    b.hash = calculateHash(b.index, b.transaction, b.previousHash);

    blockchain.push_back(b);

    cout << "Vote recorded successfully!\n";
}

// Print Blockchain
void printBlockchain() {
    cout << "\n========== BLOCKCHAIN ==========\n";

    for (auto b : blockchain) {
        cout << "\nBlock Number: " << b.index << endl;
        cout << "Transaction: " << b.transaction << endl;
        cout << "Previous Hash: " << b.previousHash << endl;
        cout << "Current Hash: " << b.hash << endl;
        cout << "-----------------------------\n";
    }
}

// Validate Blockchain
void validateChain() {
    for (int i = 0; i < blockchain.size(); i++) {

        if (blockchain[i].hash != calculateHash(
            blockchain[i].index,
            blockchain[i].transaction,
            blockchain[i].previousHash)) {

            cout << "Blockchain is NOT valid!\n";
            return;
        }

        if (i > 0 && blockchain[i].previousHash != blockchain[i - 1].hash) {
            cout << "Blockchain is NOT valid!\n";
            return;
        }
    }

    cout << "Blockchain is valid!\n";
}

int main() {

    Block first;
    first.index = 0;
    first.transaction = "Genesis Block";
    first.previousHash = "0";
    first.hash = calculateHash(first.index, first.transaction, first.previousHash);

    blockchain.push_back(first);

    int choice;

    do {
        cout << "\n===== VOTING MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Candidate\n";
        cout << "2. Add Voter\n";
        cout << "3. Cast Vote\n";
        cout << "4. Print Blockchain\n";
        cout << "5. Validate Chain\n";
        cout << "6. Exit\n";

        choice = readNumber("Enter your choice: ");

        switch (choice) {
            case 1:
                addCandidate();
                break;

            case 2:
                addVoter();
                break;

            case 3:
                castVote();
                break;

            case 4:
                printBlockchain();
                break;

            case 5:
                validateChain();
                break;

            case 6:
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
