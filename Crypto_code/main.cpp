#include <iostream>
#include <string>

using namespace std;

struct Wallet {
    string name;
    int btc;
    int eth;
};

int getTotalValue(Wallet w, int rate_btc, int rate_eth) {
    return (w.btc * rate_btc) + (w.eth * rate_eth);
}

int applyTransfer(Wallet &from, Wallet &to, string coin, int amount, string &ledger) {
    if (coin == "BTC") {
        if (from.btc >= amount) {
            from.btc = from.btc - amount;
            to.btc = to.btc + amount;
            ledger = ledger + "* " + from.name + " sent " + to_string(amount) + " BTC to " + to.name + " *\n";
            return 1;
        } else {
            cout << "* Error: Insufficient BTC balance in " << from.name << "'s wallet. *" << endl;
            return 0;
        }
    } else if (coin == "ETH") {
        if (from.eth >= amount) {
            from.eth = from.eth - amount;
            to.eth = to.eth + amount;
            ledger = ledger + "* " + from.name + " sent " + to_string(amount) + " ETH to " + to.name + " *\n";
            return 1;
        } else {
            cout << "* Error: Insufficient ETH balance in " << from.name << "'s wallet. *" << endl;
            return 0;
        }
    } else {
        cout << "* Error: Unsupported coin. *" << endl;
        return 0;
    }
}

int main() {
    Wallet u1 = {"Drax", 1, 10};
    Wallet u2 = {"Echo", 1, 25};

    int rate_btc = 60000;
    int rate_eth = 3000;

    string ledger = "TRANSACTION LEDGER\n";
    bool has_transactions = false;

    int choice = 0;
    string sender, receiver, coin;
    int amount;

    while (choice != 5) {
        cout << "\nCRYPTO WALLET LEDGER SIMULATOR" << endl;
        cout << "1. View Wallet Balances & Total Portfolio Value" << endl;
        cout << "2. Record Peer to Peer Coin Transfer" << endl;
        cout << "3. Update Coin Conversion Rates" << endl;
        cout << "4. View Transaction Ledger" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter choice (1 to 5): ";
        cin >> choice;

        if (choice == 1) {
            cout << "\nWALLET BALANCES" << endl;
            cout << "* " << u1.name << " > BTC: " << u1.btc << " | ETH: " << u1.eth
                 << " | Total Value: $" << getTotalValue(u1, rate_btc, rate_eth) << " *" << endl;
            cout << "* " << u2.name << " > BTC: " << u2.btc << " | ETH: " << u2.eth
                 << " | Total Value: $" << getTotalValue(u2, rate_btc, rate_eth) << " *" << endl;
        } else if (choice == 2) {
            cout << "\nPEER TO PEER TRANSFER" << endl;
            cout << "Enter Sender (Drax or Echo): ";
            cin >> sender;
            cout << "Enter Receiver (Drax or Echo): ";
            cin >> receiver;
            cout << "Enter Coin (BTC or ETH): ";
            cin >> coin;
            cout << "Enter Amount: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "* Error: Transfer amount must be greater than zero. *" << endl;
            } else if (sender == receiver) {
                cout << "* Error: Sender and receiver cannot be the same. *" << endl;
            } else if (sender == "Drax" && receiver == "Echo") {
                if (applyTransfer(u1, u2, coin, amount, ledger) == 1) {
                    has_transactions = true;
                    cout << "* Transfer successful! *" << endl;
                }
            } else if (sender == "Echo" && receiver == "Drax") {
                if (applyTransfer(u2, u1, coin, amount, ledger) == 1) {
                    has_transactions = true;
                    cout << "* Transfer successful! *" << endl;
                }
            } else {
                cout << "* Error: Invalid sender or receiver name. *" << endl;
            }

            cout << "\nUPDATED BALANCES & LEDGER" << endl;
            cout << "* " << u1.name << " > BTC: " << u1.btc << " | ETH: " << u1.eth
                 << " | Value: $" << getTotalValue(u1, rate_btc, rate_eth) << " *" << endl;
            cout << "* " << u2.name << " > BTC: " << u2.btc << " | ETH: " << u2.eth
                 << " | Value: $" << getTotalValue(u2, rate_btc, rate_eth) << " *" << endl;
            cout << "\n" << ledger << endl;
        } else if (choice == 3) {
            cout << "\nUPDATE CONVERSION RATES" << endl;
            cout << "Enter Coin to update (BTC or ETH): ";
            cin >> coin;
            cout << "Enter New USD Price: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "* Error: Price must be positive. *" << endl;
            } else if (coin == "BTC") {
                rate_btc = amount;
                cout << "* BTC rate updated to $" << rate_btc << " *" << endl;
            } else if (coin == "ETH") {
                rate_eth = amount;
                cout << "* ETH rate updated to $" << rate_eth << " *" << endl;
            } else {
                cout << "* Error: Unsupported coin. *" << endl;
            }

            cout << "\nRECALCULATED PORTFOLIO VALUES" << endl;
            cout << "* " << u1.name << " Total Value: $" << getTotalValue(u1, rate_btc, rate_eth) << " *" << endl;
            cout << "* " << u2.name << " Total Value: $" << getTotalValue(u2, rate_btc, rate_eth) << " *" << endl;
        } else if (choice == 4) {
            cout << "\n" << ledger << endl;
            if (!has_transactions) {
                cout << "* No new transactions recorded in this session. *" << endl;
            }
        } else if (choice == 5) {
            cout << "* Exiting Crypto Wallet Ledger Simulator. Goodbye! *" << endl;
        } else {
            cout << "* Error: Invalid menu selection. *" << endl;
        }
    }

    return 0;
}
