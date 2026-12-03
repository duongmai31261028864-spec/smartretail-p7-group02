```markdown
# System Architecture — SmartRetail P7 (Group 02)

## 1. Overall Program Flow
The program accepts command-line arguments `<data_folder> [store_id] [pick_list]` and reads 4 CSV files (`products.csv`, `inventory.csv`, `sales_history.csv`, `store_layout.csv`). If a file is missing, it prints a clear error message to `cerr` and exits safely without crashing. Invalid rows (negative values, malformed dates such as `2026-13-01`, duplicate keys, or unknown product IDs) are skipped with a warning printed to `cerr` including the line number. Once loaded into `vector<struct>`, the system computes the 7-day moving average demand, Reorder Point (ROP), stock status, order quantities, sorts items by priority, and outputs both the replenishment plan and the warehouse picking route length.

## 2. Core Function Flowchart & Pseudocode
- [T02 - Load Products & Sales History](flowcharts/T02-load-sales.md)
- [T03 - Core Replenishment Status (`replStatus`)](flowcharts/T03-repl-status.md)

## 3. Function Hierarchy & Data Structures

### Function Call Tree
```text
main
 ├── loadProducts
 │    ├── splitCsvLine
 │    └── productExists
 ├── loadSalesHistory
 │    ├── splitCsvLine
 │    ├── isValidDate
 │    ├── productExists
 │    └── isDuplicateSale
 ├── loadInventory (T04)
 ├── loadStoreLayout (T04)
 ├── dailyDemand / reorderPoint / replStatus / orderQuantity (T03, T06)
 ├── sortPlan / printPlan (T06)
 └── parsePickList / findShelf / stepsBetween / routeLength / printRoute (T05, T08, T09)