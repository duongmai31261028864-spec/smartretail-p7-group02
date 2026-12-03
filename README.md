SmartRetail P7 - Demand & Replenishment Planner
A C++17 console application that forecasts product demand from historical sales data, generates store replenishment order plans, and calculates warehouse picking route distances.
1. Team Members (Group 02)
No.	Full Name	GitHub Username	Role
1	Mai Tuyet Anh Duong	`duongmai31261028864-spec`	Team Leader
2	Pham Ngoc Mai Thuyen	`AnnnieYang`	Member
3	Trinh Nguyen Anh Thu	`tthu53479-beep`	Member
4	Tran Quang Duy	`tranduy17042008-star`	Member
2. Task Assignment Table
Task ID	Task Description	Functions / Files	Assignee	Notes
T01	Repository setup, project folder structure, CLI argument parsing, and main workflow	`main()`, directory structure	Duong Mai	Project skeleton & CLI
T02	Read input CSV files and perform data validation / error handling	CSV readers for products, inventory, sales history, and store layout	AnnnieYang	Invalid data filtering and warnings
T03	Calculate demand, Reorder Point (ROP), order quantity, and days of cover	`dailyDemand()`, `reorderPoint()`, `orderQuantity()`	`tthu53479-beep`	Inventory metrics calculation
T04	Classify replenishment status	`replStatus()`	`tthu53479-beep`	Core function
T05	Parse the picking list and calculate warehouse distance between two shelf locations	`parsePickList()`, `stepsBetween()`	`tranduy17042008-star`	Flowchart and pseudocode
T06	Recursive binary search for shelf locations and picking route calculation	`findShelf()`, `routeLength()`, `printRoute()`	`tranduy17042008-star`	Recursion and route computation
T07	Design test cases and execute end-to-end integration testing	`tests/`	All Members	Quality assurance
3. Build and Run Instructions
Prerequisites
A C++ compiler supporting the C++17 standard (e.g., `g++`).
Build Command
Create the output directory if it does not exist, then compile:
```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p7
```
Run the Program
On Linux/macOS:
```bash
./bin/p7 data/sample
```
On Windows:
```bash
bin\p7.exe data\sample
```
Run with full arguments:
```bash
./bin/p7 data/full S002 P005,P021,P029,P020
```
System Parameters
Parameter	Value
`lead_time`	3
`safety_days`	2
`review\_period`	7
4. Assumptions & Limitations
4.1 Data Validation & Error Handling
Invalid Records: Invalid lines are skipped with a warning printed to `std::cerr`, including the line number. Examples include:
Missing columns or non-numeric values in numeric fields.
Negative numbers, such as `units_sold < 0`, `stock < 0`, or `price < 0`.
Invalid shelf coordinates, such as `aisle < 1` or `position < 1`.
Malformed or non-existent dates.
Unknown `product_id` values not found in `products.csv`.
Duplicate Keys: The first valid occurrence is kept. Subsequent duplicates are ignored with a warning.
Missing Input Files: If a required CSV file cannot be opened, the program reports an error and exits safely.
4.2 Business Logic Assumptions
Scope Boundary: The program computes replenishment order quantities and warehouse picking route distances.
Default Stock: If a product has no corresponding stock entry for the target store in `inventory.csv`, its current stock is assumed to be `0`.
Fixed Replenishment Parameters: `lead_time = 3` days, `safety_days = 2` days, and `review\_period = 7` days.
Demand Forecasting: Daily demand is calculated as the average units sold over the 7 most recent available days for that store and product, including days with zero units sold. If fewer than 7 days exist, all available days are used.
Division by Zero: When `demand == 0`, Days of Cover (`Cover`) is displayed as `inf`.
Order Quantity: Order quantities are rounded up using `ceil()`. If the computed quantity is less than or equal to zero, or the replenishment status is `OK`, the order quantity is set to `0`.
Picking Route: Every picking route starts at `ENTRANCE (0, 0)`. Products without a shelf assignment in `store_layout.csv` are reported and skipped when calculating total steps.