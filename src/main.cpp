#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>

using namespace std;
// === TASK T05: Pick List Parsing & Warehouse Distance ===

vector<string> parsePickList(const string& rawList) {
    vector<string> items;
    stringstream ss(rawList);
    string token;

    while (getline(ss, token, ',')) {
        size_t start = token.find_first_not_of(" \t\r\n");
        size_t end = token.find_last_not_of(" \t\r\n");

        if (start != string::npos && end != string::npos) {
            items.push_back(token.substr(start, end - start + 1));
        }
    }

    return items;
}

int stepsBetween(int aisleA, int posA, int aisleB, int posB) {
    return abs(aisleA - aisleB) * 10 + abs(posA - posB);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: p7 <data_folder> [store_id] [pick_list]" << endl;
        return 1;
    }

    string dataFolder = argv[1];
    string storeId = (argc >= 3) ? argv[2] : "S001";
    string pickListStr = (argc >= 4) ? argv[3] : "P005,P001,P008";

    cout << "Data folder: " << dataFolder << endl;
    cout << "Store ID: " << storeId << endl;
    cout << "Pick list: " << pickListStr << endl;

    return 0;
}