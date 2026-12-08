# System Architecture — SmartRetail P7 (Group 02)

## 1. Overall Program Flow

The program accepts command-line arguments: `data_folder`, optional `store_id`, and optional `pick_list`.

It performs the following steps:

1. Checks whether the required data folder argument is provided.
2. Reads the four required CSV files: `products.csv`, `sales_history.csv`, `inventory.csv`, and `store_layout.csv`.
3. Checks whether all required files are loaded successfully. If loading fails, it displays an error message and exits.
4. Parses the comma-separated pick list into a vector of product IDs.
5. Displays the number of loaded products, sales records, inventory records, shelf records, and pick list items.
6. Exits the program.

## 2. Core Function Flowchart & Pseudocode

- [T02 - Load Products & Sales History](flowcharts/T02-load-sales.md)
- [T03 - Core Replenishment Status (`replStatus`)](flowcharts/T03-repl-status.md)

## 3. Function Hierarchy & Data Structures

### Function Call Tree

```text
main
|-- loadProducts
|   |-- splitCsvLine
|   |-- productExists
|
|-- loadSalesHistory
|   |-- splitCsvLine
|   |-- isValidDate
|   |-- productExists
|   |-- isDuplicateSale
|
|-- loadInventory
|   |-- splitCsvLine
|   |-- productExists
|   |-- isDuplicateInventory
|   |-- parseStrictIntT04
|
|-- loadStoreLayout
|   |-- splitCsvLine
|   |-- productExists
|   |-- isDuplicateShelf
|   |-- parseStrictIntT8
|   |-- parseStrictIntT04
|
|-- parsePickList
```

### Pseudocode: replStatus

**Input:** `k` (current stock), `rop` (Reorder Point)

**Output:** Inventory status

```text
FUNCTION replStatus(k, rop)
    IF k == 0 THEN
        RETURN "STOCKOUT"
    ELSE IF k < rop / 2.0 THEN
        RETURN "URGENT"
    ELSE IF k <= rop THEN
        RETURN "REORDER NOW"
    ELSE
        RETURN "OK"
    END IF
END FUNCTION
```

**Explanation:**

- `k == 0`: No stock available, return "STOCKOUT".
- `k < rop / 2.0`: Stock is below half of the Reorder Point, return "URGENT".
- `k <= rop`: Stock is at or below the Reorder Point, return "REORDER NOW".
- Otherwise, return "OK".

### Data Structures

The system uses five main structures to organize retail data.

| Struct | Members | Purpose |
|---|---|---|
| Product | productId, name, category, brand, price, rating | Stores product information. |
| InventoryItem | storeId, productId, stock | Stores inventory quantities for each product at a store. |
| SalesRecord | date, storeId, productId, unitsSold | Stores daily sales information. |
| Shelf | productId, aisle, position | Stores the location of each product on the shelf. |
| ReplenishmentPlan | productId, avgDailyDemand, stock, rop, coverDays, hasInfiniteCover, status, orderQty | Stores inventory calculations and replenishment recommendations. |

### Input/Output Specification

#### 1. Command-line Inputs

| Argument | Description | Default |
|---|---|---|
| data_folder | Directory containing the CSV files | Required |
| store_id | Store identifier | S001 |
| pick_list | Comma-separated product IDs | P005,P001,P008 |

**Usage:**

`p7 <data_folder> [store_id] [pick_list]`

#### 2. CSV File Inputs

| File | Required Data |
|---|---|
| products.csv | productId, name, category, brand, price, rating |
| sales_history.csv | date, storeId, productId, unitsSold |
| inventory.csv | storeId, productId, stock |
| store_layout.csv | productId, aisle, position |

#### 3. Program Outputs

The program displays:

- Number of products loaded.
- Number of sales records loaded.
- Number of inventory items loaded.
- Number of shelves loaded.
- Number of product IDs in the parsed pick list.

#### 4. Error Handling

The system handles file access errors and invalid CSV records.

- If the required data folder argument is missing, the program displays a usage message and exits.
- If a required CSV file cannot be opened, the program displays an error message and exits.
- Empty rows are skipped.
- Rows with an incorrect number of columns or invalid required fields are skipped with warning messages.
- Duplicate product IDs, sales records, inventory records, and shelf records are skipped.
- Records containing unknown product IDs are skipped.
- Invalid dates are rejected with warning messages.
- Invalid numeric values and negative values for price, rating, stock, or units sold are rejected.
- Invalid aisle and position values, including values smaller than 1, are rejected.
- Valid records are stored while invalid records are skipped.

### Algorithm Explanation

#### 1. Sorting Algorithm – Selection Sort

The system uses Selection Sort to organize the replenishment plan.

**Main functions:**

- `sortPlan()`: Sorts the replenishment plan.
- `comesBefore()`: Compares two replenishment items.
- `statusPriority()`: Assigns priority levels to stock statuses.

**Sorting criteria:**

1. STOCKOUT has the highest priority.
2. URGENT comes next.
3. REORDER NOW comes after URGENT.
4. OK has the lowest priority.
5. Items with finite stock coverage are placed before items with infinite coverage.
6. Items with fewer coverage days are placed first.
7. Product IDs are used as the final comparison criterion.

**How it works:**

Selection Sort repeatedly finds the item that should appear first among the remaining unsorted items and places it in the correct position.

**Time Complexity:**

- Best case: O(n²)
- Average case: O(n²)
- Worst case: O(n²)

#### 2. Searching Algorithm – Binary Search

The system uses Binary Search to find a product's shelf location.

**Main functions:**

- `binarySearchShelf()`: Recursively searches for a product ID in the sorted shelf vector.
- `findShelf()`: Calls Binary Search and returns the matching shelf information.

**How it works:**

1. Calculate the middle index of the current search range.
2. Compare the middle product ID with the target product ID.
3. If they match, return the middle index.
4. If the middle product ID is smaller, search the right half.
5. Otherwise, search the left half.
6. If `left > right`, return -1 because the product was not found.

**Time Complexity:**

- Best case: O(1)
- Average case: O(log n)
- Worst case: O(log n)

**Important:** Binary Search requires the shelf vector to be sorted by `productId` before searching.

#### 3. Recursion

The system uses recursion in the `binarySearchShelf()` function.

**Base Case:**

If `left > right`, the search range is empty, so the function returns `-1`.

**Recursive Cases:**

- If the middle product ID is smaller than the target, the function calls itself with `mid + 1` as the new left boundary.
- Otherwise, it calls itself with `mid - 1` as the new right boundary.

**Advantages:**

- Reduces the search range by half in each recursive call.
- Makes the searching process easier to understand.
- Provides O(log n) time complexity.