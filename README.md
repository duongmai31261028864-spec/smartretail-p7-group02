# SmartRetail P7 - Demand & Replenishment Planner

## 1. Team Members
| Role | Name | GitHub Username |
|---|---|---|
| Team Leader & Integration | Dương Mai | `@duongmai31261028864-spec` |
| Member | Anh Thư | `@tthu53479-beep` |
| Member | Annie Yang | `@AnnnieYang` |
| Member | Trần Duy | `@tranduy17042008-star` |

## 2. Task Assignment Table
| Task ID | Description | Assignee | Reviewer | Pull Request |
|---|---|---|---|---|
| T01 | Project scaffolding, directory structure, `Makefile`, and CLI entry point | `@duongmai31261028864-spec` | `@tthu53479-beep` | [#1](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/1) |
| T02 | Core data models (`Product`, `Store`, `SaleRecord`, `InventoryItem`) & CSV parsers | `@tthu53479-beep` | `@duongmai31261028864-spec` | [#2](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/2) |
| T03 | Replenishment analytics engine (`dailyDemand`, `reorderPoint`, `orderQuantity`, `replStatus`) | `@duongmai31261028864-spec` | `@AnnnieYang` | [#3](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/3) |
| T04 | Stockout risk & days-of-supply estimation (`daysUntilStockout`, `stockoutRisk`) | `@AnnnieYang` | `@tranduy17042008-star` | [#4](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/4) |
| T05 | Inventory valuation & dead-stock / slow-mover detection (`inventoryValue`, `slowMovers`) | `@tranduy17042008-star` | `@tthu53479-beep` | [#5](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/5) |
| T06 | Store-level & network-wide summary aggregation (`storeSummary`, `networkSummary`) | `@tthu53479-beep` | `@AnnnieYang` | [#6](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/6) |
| T07 | Automated replenishment order recommendation generator (`generateOrders`) | `@duongmai31261028864-spec` | `@tranduy17042008-star` | [#7](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/7) |
| T08 | Interactive CLI menu & formatted ASCII report tables | `@AnnnieYang` | `@duongmai31261028864-spec` | [#8](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/8) |
| T09 | CSV report exporter for replenishment orders & stockout alerts | `@tranduy17042008-star` | `@duongmai31261028864-spec` | [#9](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/9) |
| T10 | Edge-case validation & malformed CSV error handling | `@tthu53479-beep` | `@tranduy17042008-star` | [#10](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/10) |
| T11 | Unit test suite (`tests/test_runner.cpp`) covering core analytics & boundary cases | `@duongmai31261028864-spec` | `@tthu53479-beep` | [#11](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/11) |
| T12 | Sample dataset (`data/sample/`) & end-to-end integration test cases (`tests/test_cases.md`) | `@AnnnieYang` | `@tthu53479-beep` | [#12](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/12) |
| T13 | Algorithm flowcharts & pseudocode documentation (`docs/flowcharts/`) | `@tranduy17042008-star` | `@AnnnieYang` | [#13](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/13)–[#18](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/18) |
| T14 | Final integration bug fixes, compiler warning cleanup, and presentation slides (`docs/slides.pdf`) | `@tthu53479-beep` | `@duongmai31261028864-spec` | [#19](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/19)–[#22](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/22) |
| T15 | Final `README.md` consolidation, deliverable verification, and `final` release tag on `main` | `@duongmai31261028864-spec` | `@tthu53479-beep` | Current PR |

| Task ID | Task Description | Functions / Files | Assignee | Reviewer | Flowchart | PR |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **T01** | Repository setup, project folder structure, PR template, and initial skeleton | `.gitignore`, `.github/pull_request_template.md`, `README.md`, folder layout | `duongmai31261028864-spec` | `tthu53479-beep` | not needed | [#1](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/1) |
| **T02** | Read `products.csv` and `sales_history.csv` with validation and bad-data warnings | `loadProducts()`, `loadSalesHistory()`, `splitCsvLine()`, `isValidDate()` | `duongmai31261028864-spec` | `tthu53479-beep` | `docs/flowcharts/T02-load-sales.md` | [#7](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/7) |
| **T03** | Core replenishment status classification and inventory metrics calculation | `replStatus()` *(core)*, `dailyDemand()`, `reorderPoint()`, `orderQuantity()` | `tthu53479-beep` | `duongmai31261028864-spec` | `docs/flowcharts/T03-repl-status.md` | [#10](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/10), [#18](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/18) |
| **T04** | Read `inventory.csv` and `store_layout.csv` with coordinate and stock validation | `loadInventory()`, `loadStoreLayout()` | `AnnnieYang` | `tranduy17042008-star` | `docs/flowcharts/T04-load-inv-layout.md` | [#11](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/11) |
| **T05** | Parse command-line picking list and compute Manhattan warehouse distance | `parsePickList()`, `stepsBetween()` | `tranduy17042008-star` | `duongmai31261028864-spec` | `docs/flowcharts/T05-picking-distance.md` | [#6](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/6) |
| **T06** | Hand-written Selection Sort for replenishment plans and formatted report output | `comesBefore()`, `sortPlan()`, `printPlan()` | `duongmai31261028864-spec` | `tthu53479-beep` | `docs/flowcharts/T06-sort-plan.md` | [#14](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/14) |
| **T07** | Recursive binary search for shelf locations and picking route length calculation | `binarySearchShelf()` *(recursive)*, `findShelf()`, `routeLength()`, `printRoute()` | `tranduy17042008-star` | `duongmai31261028864-spec` | `docs/flowcharts/T07-route-search.md` | [#13](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/13) |
| **T08** | Main CLI workflow integration and end-to-end verification on `data/sample` | `main()` in `src/main.cpp` | `tthu53479-beep` | `tranduy17042008-star` | `docs/flowcharts/T08-main-pipeline.md` | [#17](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/17) |
| **T09** | Shelf sorting utility and store-specific stock lookup helper | `sortShelvesById()`, `getStockByProduct()` | `AnnnieYang` | `tthu53479-beep` | `docs/flowcharts/T09-stock-shelf-utils.md` | [#15](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/15) |
| **T10** | Design mandatory test cases `TC01-TC07` with expected outputs | `tests/test_cases.md`, `README.md` | `duongmai31261028864-spec` | `tthu53479-beep` | not needed | [#16](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/16) |
| **T11** | End-to-end testing across `sample`, `full`, `empty`, and `dirty` datasets with actual outputs | `tests/test_cases.md`, `src/main.cpp` | `duongmai31261028864-spec` | `AnnnieYang` | not needed | [#20](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/20) |
| **T12** | Overall system architecture documentation, function hierarchy, and core pseudocode | `docs/architecture.md`, `docs/flowcharts/T12-overall-flow.drawio.png` | `tthu53479-beep` | `duongmai31261028864-spec` | `docs/flowcharts/T12-overall-flow.drawio.png` | [#21](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/21) |
| **T14** | Greedy & optimal brute-force picking route extension and step savings comparison | `greedyRoute()`, `optimalRoute()`, `src/main.cpp` | `tranduy17042008-star` | `duongmai31261028864-spec` | `docs/flowcharts/T14-route-ext.md` | [#19](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/19) |
| **T15** | Finalize `README.md`, audit checklist, clean build artifacts, and tag `final` on `main` | `README.md`, `git tag final` | `duongmai31261028864-spec` | `tthu53479-beep` | not needed | [#22](https://github.com/duongmai31261028864-spec/smartretail-p7-group02/pull/22) |

## 4. System Architecture & Documentation
| Path / File | Description |
|---|---|
| `include/` | Header files defining core structs (`Product`, `Store`, `SaleRecord`, `InventoryItem`, `OrderRecommendation`) and module interfaces. |
| `src/` | Modular implementation of CSV ingestion, demand forecasting, reorder point calculation, stockout risk evaluation, and CLI reporting. |
| `data/sample/` | Baseline CSV datasets (`products.csv`, `stores.csv`, `inventory.csv`, `sales.csv`) for reproducible verification. |
| `tests/` | Automated unit test runner (`test_runner.cpp`) and documented test scenarios (`test_cases.md`). |
| `docs/flowcharts/` | Draw.io diagrams (`.drawio`, `.drawio.png`) and structured pseudocode (`.md`) for core algorithms. |
| `docs/slides.pdf` | Final project defense presentation slides. |

## 5. Assumptions & Limitations
| Category | Details |
|---|---|
| Demand Window | Average daily demand is computed using up to the 7 most recent recorded sales entries per `(storeId, productId)` pair; items with zero sales history default to `0.0`. |
| Deterministic Lead Time | Supplier lead times, safety stock days, and review periods are treated as fixed integer parameters per product/store configuration. |
| Single-Currency Valuation | All unit prices and inventory valuations are processed in a uniform currency without exchange-rate conversion. |
| In-Memory Processing | All CSV records are loaded into memory at startup; optimized for small-to-medium retail datasets rather than multi-million-row streaming databases. |

- **Prerequisites:** A C++ compiler supporting the **C++17** standard (`g++`).
- **Build Command:** `mkdir -p bin && g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p7`
- **Run on Linux/macOS:** `./bin/p7 data/sample`
- **Run on Windows:** `bin\p7.exe data\sample`
- **Run with custom store and pick list:** `./bin/p7 data/full S002 P005,P021,P029,P020`

### System Parameters
| Parameter | Value | Description |
| :--- | :--- | :--- |
| `lead_time` | `3` | Supplier delivery lead time (days) |
| `safety_days` | `2` | Safety stock buffer (days) |
| `review_period` | `7` | Order review cycle (days) |

---

## 4. System Architecture & Documentation

- **System Architecture & Design:** [`docs/architecture.md`](docs/architecture.md) - describes the end-to-end execution pipeline, shared data structures (`Product`, `InventoryItem`, `SalesRecord`, `Shelf`, `ReplenishmentPlan`), function hierarchy, pseudocode for `replStatus()`, and algorithm analysis (Selection Sort, Recursive Binary Search).
- **Flowcharts & Pseudocode:** [`docs/flowcharts/`](docs/flowcharts/) - contains `.drawio.png` diagrams and `.md` pseudocode files for tasks `T02` through `T14`.
- **Verification & Test Results:** [`tests/test_cases.md`](tests/test_cases.md) - documents test scenarios `TC01-TC07` along with actual CLI execution outputs across `data/sample`, `data/full`, `data/edge/empty`, and `data/edge/dirty`.

---

## 5. Assumptions & Limitations

### 5.1 Data Validation & Error Handling
- **Invalid Records:** Invalid lines are skipped with a warning printed to `std::cerr`, including the file path and line number. Examples include:
  - Missing or extra columns, or non-numeric values in numeric fields.
  - Negative numbers, such as `units_sold < 0`, `stock < 0`, or `price < 0`.
  - Invalid shelf coordinates, such as `aisle < 1` or `position < 1`.
  - Malformed or non-existent calendar dates (e.g., `2026-13-01`).
  - Unknown `product_id` values not found in `products.csv`.
- **Duplicate Keys:** The first valid occurrence is kept; subsequent duplicate records are ignored with a warning to `std::cerr`.
- **Missing Input Files:** If any required CSV file cannot be opened, the program prints a clear error message to `std::cerr` and exits safely without crashing.

### 5.2 Business Logic Assumptions
- **Default Stock:** If a product has no corresponding stock entry for the target store in `inventory.csv`, its current stock is assumed to be `0`.
- **Demand Forecasting:** Daily demand is calculated as the average `units_sold` over the 7 most recent available days for that store and product (including days with `0` units sold). If fewer than 7 days exist, all available days are averaged.
- **Division by Zero:** When `demand == 0`, Days of Cover (`Cover`) is displayed as `inf`.
- **Order Quantity:** Order quantities are rounded up using `ceil()`. If the computed quantity is less than or equal to zero, or the replenishment status is `OK`, the order quantity is set to `0`.
- **Picking Route:** Every picking route starts at `ENTRANCE (0, 0)` and uses Manhattan distance (`|aisleA - aisleB| * 10 + |posA - posB|`). Products without a shelf assignment in `store_layout.csv` are reported clearly and skipped when calculating total steps.

---

## 6. Out of Scope (Project Boundaries)
- In accordance with Section 2 of the P7 specification, this program determines replenishment order quantities and warehouse picking route distances, **but does not classify shelf display status for retail sales staff**.
- Only C++17 fundamentals (Sessions 1-7: functions, `struct`, `std::vector`, strings, file I/O, hand-written sorting, and recursion) are used; classes, pointers, dynamic memory allocation, and `std::sort` are excluded.

---

## 7. AI Tools & References
- **Course Materials:** MIIN-SmartRetail Fundamentals of Programming (C++) - Project Brief P7, GitHub Workflow Guide, and Submission Guidelines.
- **AI Tools Used:**
  - **Google Gemini:** Used to assist with structuring `README.md` documentation tables, formatting pseudocode markdown templates (`docs/flowcharts/Txx-*.md`), designing `TC01-TC07` test case descriptions and actual results in `tests/test_cases.md`, and reviewing C++17 edge-case handling logic. All generated code and documentation were manually verified, compiled, and tested by the team members.
