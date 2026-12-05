# SmartRetail P7 - Demand & Replenishment Planner

A C++17 console application that forecasts product demand from historical sales data, generates store replenishment order plans, and calculates warehouse picking route distances.

## 1. Team Members (Group 02)

| No. | Full Name | GitHub Username | Role |
| :--- | :--- | :--- | :--- |
| 1 | Mai Tuyet Anh Duong | `duongmai31261028864-spec` | Team Leader |
| 2 | Pham Ngoc Mai Thuyen | `AnnnieYang` | Member |
| 3 | Trinh Nguyen Anh Thu | `tthu53479-beep` | Member |
| 4 | Tran Quang Duy | `tranduy17042008-star` | Member |

**Instructor:** `vvvanthe`

---

## 2. Task Assignment Table

| Task ID | Task Description | Functions / Files | Assignee | Reviewer | Flowchart | PR |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **T01** | Repository setup, project folder structure, PR template, and initial skeleton | `.gitignore`, `.github/pull_request_template.md`, `README.md`, folder layout | `duongmai31261028864-spec` | `tthu53479-beep` | not needed | #1 |
| **T02** | Read `products.csv` and `sales_history.csv` with validation and bad-data warnings | `loadProducts()`, `loadSalesHistory()`, `splitCsvLine()`, `isValidDate()` | `duongmai31261028864-spec` | `tthu53479-beep` | `docs/flowcharts/T02-load-sales.md` | #7 |
| **T03** | Core replenishment status classification and inventory metrics calculation | `replStatus()` *(core)*, `dailyDemand()`, `reorderPoint()`, `orderQuantity()` | `tthu53479-beep` | `duongmai31261028864-spec` | `docs/flowcharts/T03-repl-status.md` | #10 |
| **T04** | Read `inventory.csv` and `store_layout.csv` with coordinate and stock validation | `loadInventory()`, `loadStoreLayout()` | `AnnnieYang` | `tranduy17042008-star` | `docs/flowcharts/T04-load-inventory-layout.md` | #8 |
| **T05** | Parse command-line picking list and compute Manhattan warehouse distance | `parsePickList()`, `stepsBetween()` | `tranduy17042008-star` | `duongmai31261028864-spec` | `docs/flowcharts/T05-picklist-steps.md` | #6 |
| **T06** | Hand-written Selection Sort for replenishment plans and formatted report output | `comesBefore()`, `sortPlan()`, `printPlan()` | `duongmai31261028864-spec` | `AnnnieYang` | `docs/flowcharts/T06-sort-plan.md` | *(M3)* |
| **T07** | Recursive binary search for shelf locations and picking route length calculation | `binarySearchShelf()` *(recursive)*, `findShelf()`, `routeLength()`, `printRoute()` | `tranduy17042008-star` | `duongmai31261028864-spec` | `docs/flowcharts/T07-route-search.md` | *(M3)* |
| **T08** | Main CLI workflow integration and end-to-end verification on `data/sample` | `main()` in `src/main.cpp` | `tthu53479-beep` | `tranduy17042008-star` | `docs/flowcharts/T08-main-pipeline.md` | *(M3)* |
| **T09** | Shelf sorting utility and store-specific stock lookup helper | `sortShelvesById()`, `getStockByProduct()` | `AnnnieYang` | `tthu53479-beep` | `docs/flowcharts/T09-stock-shelf-utils.md` | *(M3)* |
| **T10** | Design mandatory test cases `TC01–TC07` with expected outputs and update documentation | `tests/test_cases.md`, `README.md` | `duongmai31261028864-spec` | `tthu53479-beep` | not needed | *(M3)* |

---

## 3. Build and Run Instructions

### Prerequisites
- A C++ compiler supporting the **C++17** standard (`g++`).

### Build Command
Create the output directory if it does not exist, then compile with `-Wall -Wextra` (zero warnings):
```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p7
```

### Run the Program
On Linux/macOS:
```bash
./bin/p7 data/sample
```

On Windows:
```bash
bin\p7.exe data\sample
```

Run with custom `store_id` and `pick_list` arguments:
```bash
./bin/p7 data/full S002 P005,P021,P029,P020
```

### System Parameters
| Parameter | Value | Description |
| :--- | :--- | :--- |
| `lead_time` | `3` | Supplier delivery lead time (days) |
| `safety_days` | `2` | Safety stock buffer (days) |
| `review_period` | `7` | Order review cycle (days) |

---

## 4. Assumptions & Limitations

### 4.1 Data Validation & Error Handling
- **Invalid Records:** Invalid lines are skipped with a warning printed to `std::cerr`, including the file path and line number. Examples include:
  - Missing or extra columns, or non-numeric values in numeric fields.
  - Negative numbers, such as `units_sold < 0`, `stock < 0`, or `price < 0`.
  - Invalid shelf coordinates, such as `aisle < 1` or `position < 1`.
  - Malformed or non-existent calendar dates (e.g., `2026-13-01`).
  - Unknown `product_id` values not found in `products.csv`.
- **Duplicate Keys:** The first valid occurrence is kept; subsequent duplicate records are ignored with a warning to `std::cerr`.
- **Missing Input Files:** If any required CSV file cannot be opened, the program prints a clear error message to `std::cerr` and exits safely without crashing.

### 4.2 Business Logic Assumptions
- **Default Stock:** If a product has no corresponding stock entry for the target store in `inventory.csv`, its current stock is assumed to be `0`.
- **Demand Forecasting:** Daily demand is calculated as the average `units_sold` over the 7 most recent available days for that store and product (including days with `0` units sold). If fewer than 7 days exist, all available days are averaged.
- **Division by Zero:** When `demand == 0`, Days of Cover (`Cover`) is displayed as `inf`.
- **Order Quantity:** Order quantities are rounded up using `ceil()`. If the computed quantity is less than or equal to zero, or the replenishment status is `OK`, the order quantity is set to `0`.
- **Picking Route:** Every picking route starts at `ENTRANCE (0, 0)` and uses Manhattan distance (`|aisleA - aisleB| * 10 + |posA - posB|`). Products without a shelf assignment in `store_layout.csv` are reported clearly and skipped when calculating total steps.

---

## 5. Out of Scope (Project Boundaries)
- In accordance with Section 2 of the P7 specification, this program determines replenishment order quantities and warehouse picking route distances, **but does not classify shelf display status for retail sales staff**.
- Only C++17 fundamentals (Sessions 1–7: functions, `struct`, `std::vector`, strings, file I/O, hand-written sorting, and recursion) are used; classes, pointers, dynamic memory allocation, and `std::sort` are excluded.

---

## 6. AI Tools & References
- **Course Materials:** MIIN-SmartRetail Fundamentals of Programming (C++) — Project Brief P7, GitHub Workflow Guide, and Submission Guidelines.
- **AI Tools Used:**
  - **Google Gemini:** Used to assist with structuring `README.md` documentation tables, formatting pseudocode markdown templates (`docs/flowcharts/Txx-*.md`), designing `TC01–TC07` test case descriptions in `tests/test_cases.md`, and reviewing C++17 edge-case handling logic. All generated code and documentation were manually verified, compiled, and tested by the team members.