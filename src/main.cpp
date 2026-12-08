#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <cmath>
#include <iomanip>
#include <functional>
#include <climits>

using namespace std;

// ==========================================
// TASK T03: Core Function
// Author: tthu53479-beep
// ==========================================

string replStatus(int stock, double rop)
{
    if (stock == 0)
    {
        return "STOCKOUT";
    }
    else if (stock < rop / 2.0)
    {
        return "URGENT";
    }
    else if (stock <= rop)
    {
        return "REORDER NOW";
    }
    else
    {
        return "OK";
    }
}

// ==========================================
// DATA STRUCTURES (Shared across all tasks)
// ==========================================

struct Product
{
    string productId;
    string name;
    string category;
    string brand;
    double price;
    double rating;
};

struct InventoryItem
{
    string storeId;
    string productId;
    int stock;
};

struct SalesRecord
{
    string date;
    string storeId;
    string productId;
    int unitsSold;
};

struct Shelf
{
    string productId;
    int aisle;
    int position;
};

struct ReplenishmentPlan
{
    string productId;
    double avgDailyDemand;
    int stock;
    double rop;
    double coverDays;
    bool hasInfiniteCover;
    string status;
    int orderQty;
};

// ==========================================
// TASK T02: Load Products & Sales History
// ==========================================

vector<string> splitCsvLine(const string &line)
{
    vector<string> cols;
    stringstream ss(line);
    string item;

    while (getline(ss, item, ','))
    {
        if (!item.empty() && item.back() == '\r')
        {
            item.pop_back();
        }
        cols.push_back(item);
    }

    if (!line.empty() && line.back() == ',')
    {
        cols.push_back("");
    }

    return cols;
}

bool isValidDate(const string &date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    for (int i = 0; i < 10; ++i)
    {
        if (i == 4 || i == 7)
            continue;

        if (date[i] < '0' || date[i] > '9')
            return false;
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (year < 2000 || month < 1 || month > 12 ||
        day < 1 || day > 31)
        return false;

    int daysInMonth[] = {
        0, 31, 28, 31, 30, 31,
        30, 31, 30, 31, 30, 31};

    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

    if (isLeap)
        daysInMonth[2] = 29;

    return day <= daysInMonth[month];
}

bool productExists(
    const vector<Product> &products,
    const string &productId)
{
    for (size_t i = 0; i < products.size(); ++i)
    {
        if (products[i].productId == productId)
            return true;
    }

    return false;
}

bool isDuplicateSale(
    const vector<SalesRecord> &sales,
    const string &date,
    const string &storeId,
    const string &productId)
{
    for (size_t i = 0; i < sales.size(); ++i)
    {
        if (sales[i].date == date &&
            sales[i].storeId == storeId &&
            sales[i].productId == productId)
        {
            return true;
        }
    }

    return false;
}

bool loadProducts(
    const string &path,
    vector<Product> &products)
{
    ifstream file(path);

    if (!file.is_open())
    {
        cerr << "Error: Cannot open file " << path << endl;
        return false;
    }

    string line;

    if (!getline(file, line))
        return true;

    int lineNum = 1;

    while (getline(file, line))
    {
        lineNum++;

        if (line.empty() || line == "\r")
            continue;

        vector<string> cols = splitCsvLine(line);

        if (cols.size() != 6 || cols[0].empty())
        {
            cerr << "Warning (" << path << ":" << lineNum
                 << "): Invalid column count or empty product_id"
                 << endl;
            continue;
        }

        if (productExists(products, cols[0]))
        {
            cerr << "Warning (" << path << ":" << lineNum
                 << "): Duplicate product_id " << cols[0] << endl;
            continue;
        }

        try
        {
            double price = stod(cols[4]);
            double rating = stod(cols[5]);

            if (price < 0.0 || rating < 0.0)
            {
                cerr << "Warning (" << path << ":" << lineNum
                     << "): Negative price or rating" << endl;
                continue;
            }

            products.push_back(Product{
                cols[0], cols[1], cols[2],
                cols[3], price, rating});
        }
        catch (...)
        {
            cerr << "Warning (" << path << ":" << lineNum
                 << "): Invalid numeric format" << endl;
        }
    }

    return true;
}

bool loadSalesHistory(
    const string &path,
    const vector<Product> &products,
    vector<SalesRecord> &sales)
{
    ifstream file(path);

    if (!file.is_open())
    {
        cerr << "Error: Cannot open file " << path << endl;
        return false;
    }

    string line;

    if (!getline(file, line))
        return true;

    int lineNum = 1;

    while (getline(file, line))
    {
        lineNum++;

        if (line.empty() || line == "\r")
            continue;

        vector<string> cols = splitCsvLine(line);

        if (cols.size() != 4)
        {
            cerr << "Warning (" << path << ":" << lineNum
                 << "): Invalid column count" << endl;
            continue;
        }

        string date = cols[0];
        string storeId = cols[1];
        string productId = cols[2];

        if (!isValidDate(date))
        {
            cerr << "Warning (" << path << ":" << lineNum
                 << "): Invalid date " << date << endl;
            continue;
        }

        if (storeId.empty() ||
            !productExists(products, productId))
        {
            cerr << "Warning (" << path << ":" << lineNum
                 << "): Unknown product_id " << productId << endl;
            continue;
        }

        if (isDuplicateSale(
                sales, date, storeId, productId))
        {
            cerr << "Warning (" << path << ":" << lineNum
                 << "): Duplicate key (" << date << ", "
                 << storeId << ", " << productId << ")"
                 << endl;
            continue;
        }

        try
        {
            int units = stoi(cols[3]);

            if (units < 0)
            {
                cerr << "Warning (" << path << ":" << lineNum
                     << "): Negative units_sold" << endl;
                continue;
            }

            sales.push_back(SalesRecord{
                date, storeId, productId, units});
        }
        catch (...)
        {
            cerr << "Warning (" << path << ":" << lineNum
                 << "): Invalid units_sold format" << endl;
        }
    }

    return true;
}

// ==========================================
// TASK T03: Core Replenishment Logic
// ==========================================

// ==========================================
// TASK T04: Load Inventory & Store Layout
// ==========================================
bool isDuplicateInventory(const vector<InventoryItem> &inventory,
                          const string &storeId, const string &productId)
{
    for (size_t i = 0; i < inventory.size(); ++i)
    {
        if (inventory[i].storeId == storeId && inventory[i].productId == productId)
        {
            return true;
        }
    }
    return false;
}

bool isDuplicateShelf(const vector<Shelf> &shelves, const string &productId)
{
    for (size_t i = 0; i < shelves.size(); ++i)
    {
        if (shelves[i].productId == productId)
        {
            return true;
        }
    }
    return false;
}

bool parseStrictIntT04(const string &str, int &outVal)
{
    if (str.empty())
        return false;
    try
    {
        size_t pos = 0;
        int val = stoi(str, &pos);
        if (pos != str.size())
            return false;
        outVal = val;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool loadInventory(const string &path, const vector<Product> &products, vector<InventoryItem> &inventory)
{
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Error: Cannot open file " << path << endl;
        return false;
    }

    string line;
    if (!getline(file, line))
        return true;

    int lineNum = 1;
    while (getline(file, line))
    {
        lineNum++;
        if (line.empty() || line == "\r")
            continue;

        vector<string> cols = splitCsvLine(line);
        if (cols.size() != 3)
        {
            cerr << "Warning (" << path << ":" << lineNum << "): Invalid column count" << endl;
            continue;
        }

        string storeId = cols[0];
        string productId = cols[1];
        string stockStr = cols[2];

        if (storeId.empty() || !productExists(products, productId))
        {
            cerr << "Warning (" << path << ":" << lineNum << "): Invalid store_id or unknown product_id " << productId << endl;
            continue;
        }
        if (isDuplicateInventory(inventory, storeId, productId))
        {
            cerr << "Warning (" << path << ":" << lineNum << "): Duplicate key (" << storeId << ", " << productId << ")" << endl;
            continue;
        }

        int stock = 0;
        if (!parseStrictIntT04(stockStr, stock) || stock < 0)
        {
            cerr << "Warning (" << path << ":" << lineNum << "): Invalid or negative stock" << endl;
            continue;
        }

        inventory.push_back(InventoryItem{storeId, productId, stock});
    }
    return true;
}

bool loadStoreLayout(const string &path, const vector<Product> &products, vector<Shelf> &shelves)
{
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Error: Cannot open file " << path << endl;
        return false;
    }

    string line;
    if (!getline(file, line))
        return true;

    int lineNum = 1;
    while (getline(file, line))
    {
        lineNum++;
        if (line.empty() || line == "\r")
            continue;

        vector<string> cols = splitCsvLine(line);
        if (cols.size() != 3)
        {
            cerr << "Warning (" << path << ":" << lineNum << "): Invalid column count" << endl;
            continue;
        }

        string productId = cols[0];
        string aisleStr = cols[1];
        string posStr = cols[2];

        if (!productExists(products, productId))
        {
            cerr << "Warning (" << path << ":" << lineNum << "): Unknown product_id " << productId << endl;
            continue;
        }
        if (isDuplicateShelf(shelves, productId))
        {
            cerr << "Warning (" << path << ":" << lineNum << "): Duplicate product_id " << productId << endl;
            continue;
        }

        int aisle = 0;
        int position = 0;
        if (!parseStrictIntT04(aisleStr, aisle) || !parseStrictIntT04(posStr, position) || aisle < 1 || position < 1)
        {
            cerr << "Warning (" << path << ":" << lineNum << "): Invalid aisle or position" << endl;
            continue;
        }

        shelves.push_back(Shelf{productId, aisle, position});
    }
    return true;
}

// ==========================================
// TASK T05: Pick List & Warehouse Distance
// ==========================================
vector<string> parsePickList(const string &rawList)
{
    vector<string> items;
    stringstream ss(rawList);
    string token;

    while (getline(ss, token, ','))
    {
        size_t start = token.find_first_not_of(" \t\r\n");
        size_t end = token.find_last_not_of(" \t\r\n");

        if (start != string::npos && end != string::npos)
        {
            items.push_back(token.substr(start, end - start + 1));
        }
    }

    return items;
}

int stepsBetween(int aisleA, int posA, int aisleB, int posB)
{
    return abs(aisleA - aisleB) * 10 + abs(posA - posB);
}
// ============================================================
// TASK T03 (Part 2): Demand & Order Metrics
// Author: tthu53479-beep (integrated for M3)
// ============================================================

double dailyDemand(const vector<SalesRecord>& sales,
                   const string& storeId,
                   const string& productId,
                   bool& hasSalesHistory) {
    vector<SalesRecord> matched;
    for (size_t i = 0; i < sales.size(); ++i) {
        if (sales[i].storeId == storeId && sales[i].productId == productId) {
            matched.push_back(sales[i]);
        }
    }

    if (matched.empty()) {
        hasSalesHistory = false;
        return 0.0;
    }

    hasSalesHistory = true;

    // Selection Sort by date descending (most recent first)
    for (size_t i = 0; i < matched.size(); ++i) {
        size_t maxIdx = i;
        for (size_t j = i + 1; j < matched.size(); ++j) {
            if (matched[j].date > matched[maxIdx].date) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            SalesRecord tmp = matched[i];
            matched[i] = matched[maxIdx];
            matched[maxIdx] = tmp;
        }
    }

    size_t count = matched.size() < 7 ? matched.size() : 7;
    double totalUnits = 0.0;
    for (size_t i = 0; i < count; ++i) {
        totalUnits += static_cast<double>(matched[i].unitsSold);
    }

    return totalUnits / static_cast<double>(count);
}

double reorderPoint(double avgDailyDemand, int leadTime = 3, int safetyDays = 2) {
    return avgDailyDemand * static_cast<double>(leadTime + safetyDays);
}

int orderQuantity(int stock, double avgDailyDemand, double rop, int reviewPeriod = 7) {
    if (avgDailyDemand <= 0.0) {
        return 0;
    }
    string status = replStatus(stock, rop);
    if (status == "OK") {
        return 0;
    }
    double targetLevel = rop + avgDailyDemand * static_cast<double>(reviewPeriod);
    double rawQty = targetLevel - static_cast<double>(stock);
    if (rawQty <= 0.0) {
        return 0;
    }
    return static_cast<int>(ceil(rawQty));
}
// ==========================================
// TASK T06: Sort & Print Replenishment Plan
// Author: duongmai31261028864-spec
// ==========================================
int statusPriority(const string &status)
{
    if (status == "STOCKOUT")
        return 1;
    if (status == "URGENT")
        return 2;
    if (status == "REORDER NOW")
        return 3;
    return 4; // "OK"
}

bool comesBefore(const ReplenishmentPlan &a, const ReplenishmentPlan &b)
{
    int prioA = statusPriority(a.status);
    int prioB = statusPriority(b.status);
    if (prioA != prioB)
    {
        return prioA < prioB;
    }
    if (a.hasInfiniteCover != b.hasInfiniteCover)
    {
        return !a.hasInfiniteCover; // Finite cover comes before inf
    }
    if (!a.hasInfiniteCover && !b.hasInfiniteCover)
    {
        if (abs(a.coverDays - b.coverDays) > 1e-9)
        {
            return a.coverDays < b.coverDays;
        }
    }
    return a.productId < b.productId;
}

void sortPlan(vector<ReplenishmentPlan> &plans)
{
    int n = static_cast<int>(plans.size());
    for (int i = 0; i < n - 1; ++i)
    {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j)
        {
            if (comesBefore(plans[j], plans[minIdx]))
            {
                minIdx = j;
            }
        }
        if (minIdx != i)
        {
            ReplenishmentPlan temp = plans[i];
            plans[i] = plans[minIdx];
            plans[minIdx] = temp;
        }
    }
}

void printPlan(const string &storeId, const string &methodLabel,
               const vector<ReplenishmentPlan> &plans,
               const vector<string> &noHistoryIds)
{
    cout << "REPLENISHMENT PLAN " << storeId << " (forecast: " << methodLabel << ")" << endl;
    cout << "lead_time=3 safety_days=2 review_period=7" << endl;
    cout << left << setw(8) << "Prod"
         << right << setw(8) << "AvgDay"
         << setw(8) << "Stock"
         << setw(8) << "ROP"
         << setw(8) << "Cover"
         << "  " << left << setw(13) << "Status"
         << right << setw(6) << "Order" << endl;

    int productsToOrder = 0;
    int totalUnits = 0;
    vector<ReplenishmentPlan> urgentItems;

    cout << fixed << setprecision(1);
    for (size_t i = 0; i < plans.size(); ++i)
    {
        const ReplenishmentPlan &p = plans[i];
        string coverStr = "inf";
        if (!p.hasInfiniteCover)
        {
            ostringstream oss;
            oss << fixed << setprecision(1) << p.coverDays << "d";
            coverStr = oss.str();
        }

        cout << left << setw(8) << p.productId
             << right << setw(8) << p.avgDailyDemand
             << setw(8) << p.stock
             << setw(8) << p.rop
             << setw(8) << coverStr
             << "  " << left << setw(13) << p.status
             << right << setw(6) << p.orderQty << endl;

        if (p.orderQty > 0)
        {
            productsToOrder++;
            totalUnits += p.orderQty;
        }
        if (p.status == "STOCKOUT" || p.status == "URGENT")
        {
            urgentItems.push_back(p);
        }
    }

    cout << "No sales history (no forecast):";
    if (noHistoryIds.empty())
    {
        cout << " None";
    }
    else
    {
        for (size_t i = 0; i < noHistoryIds.size(); ++i)
        {
            cout << " " << noHistoryIds[i];
        }
    }
    cout << endl;

    cout << "Products to order: " << productsToOrder
         << " (" << totalUnits << " units)" << endl;

    if (!urgentItems.empty())
    {
        cout << "Handle first:";
        for (size_t i = 0; i < urgentItems.size(); ++i)
        {
            cout << " " << urgentItems[i].productId;
            if (urgentItems[i].status == "STOCKOUT")
            {
                cout << " (out of stock)";
            }
            else
            {
                cout << " (" << fixed << setprecision(1)
                     << urgentItems[i].coverDays << " days left)";
            }
        }
        cout << endl;
    }
}
// TASK T07: Recursive Shelf Search & Route
// ==========================================

// Recursive Binary Search by product_id
int binarySearchShelf(
    const vector<Shelf> &shelves,
    const string &productId,
    int left,
    int right)
{
    if (left > right)
    {
        return -1;
    }

    int mid = left + (right - left) / 2;

    if (shelves[mid].productId == productId)
    {
        return mid;
    }

    if (shelves[mid].productId < productId)
    {
        return binarySearchShelf(
            shelves, productId, mid + 1, right);
    }

    return binarySearchShelf(
        shelves, productId, left, mid - 1);
}

// Find a shelf by product_id
bool findShelf(
    const vector<Shelf> &shelves,
    const string &productId,
    Shelf &result)
{
    int index = binarySearchShelf(
        shelves, productId, 0,
        static_cast<int>(shelves.size()) - 1);

    if (index == -1)
    {
        return false;
    }

    result = shelves[index];
    return true;
}

// Calculate total route length from ENTRANCE
int routeLength(
    const vector<string> &pickList,
    const vector<Shelf> &shelves)
{
    int totalDistance = 0;
    int currentAisle = 0;
    int currentPosition = 0;

    for (const string &productId : pickList)
    {
        Shelf shelf;

        if (!findShelf(shelves, productId, shelf))
        {
            continue;
        }

        totalDistance += stepsBetween(
            currentAisle,
            currentPosition,
            shelf.aisle,
            shelf.position);

        currentAisle = shelf.aisle;
        currentPosition = shelf.position;
    }

    return totalDistance;

}

// ==========================================
// TASK T09: Stock & Shelf Utilities
// Author: AnnnieYang
// ==========================================
void sortShelvesById(vector<Shelf>& shelves) {
    size_t n = shelves.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        size_t minIdx = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (shelves[j].productId < shelves[minIdx].productId) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Shelf temp = shelves[i];
            shelves[i] = shelves[minIdx];
            shelves[minIdx] = temp;
        }
    }
}

int getStockByProduct(const vector<InventoryItem>& inventory,
                      const string& storeId,
                      const string& productId) {
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].storeId == storeId &&
            inventory[i].productId == productId) {
            return inventory[i].stock;
        }
    }
    return 0;
}

vector<string> greedyRoute(
    const vector<string>& pickList,
    const vector<Shelf>& shelves)
{
    vector<string> remaining;
    vector<string> route;
    vector<bool> visited(pickList.size(), false);

    for (const string& id : pickList)
    {
        Shelf shelf;
        if (findShelf(shelves, id, shelf))
        {
            remaining.push_back(id);
        }
    }

    int currentAisle = 0;
    int currentPosition = 0;

    while (route.size() < remaining.size())
    {
        int bestIndex = -1;
        int bestDistance = 0;
        Shelf bestShelf;

        for (int i = 0; i < (int)remaining.size(); i++)
        {
            if (visited[i]) continue;

            Shelf candidate;
            if (!findShelf(shelves, remaining[i], candidate))
                continue;

            int distance = stepsBetween(
                currentAisle, currentPosition,
                candidate.aisle, candidate.position);

            if (bestIndex == -1 ||
                distance < bestDistance ||
                (distance == bestDistance &&
                 remaining[i] < remaining[bestIndex]))
            {
                bestIndex = i;
                bestDistance = distance;
                bestShelf = candidate;
            }
        }

        if (bestIndex == -1) break;

        visited[bestIndex] = true;
        route.push_back(remaining[bestIndex]);

        currentAisle = bestShelf.aisle;
        currentPosition = bestShelf.position;
    }

    return route;
}

vector<string> optimalRoute(
    const vector<string>& pickList,
    const vector<Shelf>& shelves)
{
    vector<string> products;

    for (const string& id : pickList)
    {
        Shelf shelf;
        if (findShelf(shelves, id, shelf))
        {
            products.push_back(id);
        }
    }

    if (products.size() > 8)
    {
        return {};
    }

    vector<string> bestRoute;
    vector<string> currentRoute;
    vector<bool> used(products.size(), false);

    int bestDistance = INT_MAX;

    function<void(int, int, int)> generateRoutes =
        [&](int currentAisle, int currentPosition, int distance)
    {
        if (currentRoute.size() == products.size())
        {
            if (distance < bestDistance)
            {
                bestDistance = distance;
                bestRoute = currentRoute;
            }
            return;
        }

        for (int i = 0; i < (int)products.size(); i++)
        {
            if (used[i])
                continue;

            Shelf shelf;
            findShelf(shelves, products[i], shelf);

            int nextDistance = distance + stepsBetween(
                currentAisle,
                currentPosition,
                shelf.aisle,
                shelf.position);

            if (nextDistance >= bestDistance)
                continue;

            used[i] = true;
            currentRoute.push_back(products[i]);

            generateRoutes(
                shelf.aisle,
                shelf.position,
                nextDistance);

            currentRoute.pop_back();
            used[i] = false;
        }
    };

    generateRoutes(0, 0, 0);

    return bestRoute;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "Usage: p7 <data_folder> [store_id] [pick_list]"
             << endl;
        return 1;
    }

    string dataDir = argv[1];
    string storeId = (argc >= 3) ? argv[2] : "S001";
    string pickListStr = (argc >= 4) ? argv[3] : "P005,P001,P008";

    vector<Product> products;
    vector<SalesRecord> sales;
    vector<InventoryItem> inventory;
    vector<Shelf> shelves;

    if (!loadProducts(dataDir + "/products.csv", products)) return 1;
    if (!loadSalesHistory(dataDir + "/sales_history.csv", products, sales)) return 1;
    if (!loadInventory(dataDir + "/inventory.csv", products, inventory)) return 1;
    if (!loadStoreLayout(dataDir + "/store_layout.csv", products, shelves)) return 1;
    sortShelvesById(shelves);

    vector<ReplenishmentPlan> plans;
    vector<string> noHistoryIds;

    for (size_t i = 0; i < products.size(); ++i)
    {
        const string &pid = products[i].productId;
        bool hasHistory = false;
        double avgDemand = dailyDemand(sales, storeId, pid, hasHistory);
        int stock = getStockByProduct(inventory, storeId, pid);
        double rop = reorderPoint(avgDemand, 3, 2);
        int qty = orderQuantity(stock, avgDemand, rop, 7);

        ReplenishmentPlan plan;
        plan.productId = pid;
        plan.avgDailyDemand = avgDemand;
        plan.stock = stock;
        plan.rop = rop;

        if (!hasHistory || avgDemand <= 0.0)
        {
            plan.hasInfiniteCover = true;
            plan.coverDays = 0.0;
            noHistoryIds.push_back(pid);
        }
        else
        {
            plan.hasInfiniteCover = false;
            plan.coverDays = static_cast<double>(stock) / avgDemand;
        }

        plan.status = replStatus(stock, rop);
        plan.orderQty = qty;
        plans.push_back(plan);
    }

    sortPlan(plans);
    printPlan(storeId, "moving_avg_7d", plans, noHistoryIds);

    vector<string> pickList = parsePickList(pickListStr);
    cout << endl << "PICKING ROUTE " << storeId << endl;
    cout << "Pick list (" << pickList.size() << " items):";
    for (size_t i = 0; i < pickList.size(); ++i)
    {
        cout << " " << pickList[i];
    }
    cout << endl;
    cout << "Total route distance: " << routeLength(pickList, shelves) << " steps" << endl;

    // T14: Greedy Route
    vector<string> greedy = greedyRoute(pickList, shelves);

    cout << "\nPICKING ROUTE" << endl;
    cout << "Greedy route: ";

    for (const string& id : greedy)
    {
        cout << id << " ";
    }

    cout << "\nGreedy distance: "
         << routeLength(greedy, shelves) << endl;

    // T14: Optimal Route
    vector<string> optimal = optimalRoute(pickList, shelves);

    int validProductCount = 0;

for (const string& id : pickList)
{
    Shelf shelf;
    if (findShelf(shelves, id, shelf))
    {
        validProductCount++;
    }
}

if (validProductCount <= 8)
    {
        cout << "Optimal route: ";

        for (const string& id : optimal)
        {
            cout << id << " ";
        }

        cout << "\nOptimal distance: "
             << routeLength(optimal, shelves) << endl;
    }
    else
    {
        cout << "Optimal route: Skipped (more than 8 products)" << endl;
    }

    return 0;
}
