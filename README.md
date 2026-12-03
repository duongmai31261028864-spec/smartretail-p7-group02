# Project P7: SmartRetail — Replenishment & Warehouse Pick-List Optimizer (Group 02)

A C++17 command-line tool that analyzes historical retail sales and current store inventory to generate prioritized replenishment plans and compute optimal warehouse picking routes.

---

## Team Members & Task Assignment

| Task ID | Deliverable / Scope | Assignee (GitHub) | Reviewer (GitHub) | Flowchart | PR |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **T01** | Repo setup, directory structure, build/run docs (`README.md`) | `duongmai31261028864-spec` | `tthu53479-beep` | N/A | #1, #5 |
| **T02** | Shared structs (`Product`, `InventoryItem`, `SalesRecord`, `Shelf`, `ReplenishmentPlan`), `loadProducts()`, `loadSalesHistory()` | `duongmai31261028864-spec` | `tthu53479-beep` | `docs/flowcharts/T02-load-sales.drawio.png` | #7 |
| **T03** | Core replenishment math: `dailyDemand()`, `reorderPoint()`, `replStatus()`, `orderQuantity()` | `tthu53479-beep` | `AnnnieYang` | `docs/flowcharts/T03-repl-status.drawio.png` | TBD |
| **T04** | Load inventory & shelf layout: `loadInventory()`, `loadStoreLayout()` | `AnnnieYang` | `tranduy17042008-star` | `docs/flowcharts/T04-load-layout.drawio.png` | TBD |
| **T05** | Pick-list parsing & distance metric: `parsePickList()`, `findShelf()`, `stepsBetween()` | `tranduy17042008-star` | `duongmai31261028864-spec` | `docs/flowcharts/T05-picklist-steps.drawio.png` | TBD |
| **T06** | Replenishment plan builder, custom sorting & formatted table output (`buildReplenishmentPlan()`, `sortPlan()`, `printPlan()`) | `tthu53479-beep` | `duongmai31261028864-spec` | `docs/flowcharts/T06-sort-plan.drawio.png` | TBD |
| **T07** | System architecture & data flow documentation (`docs/architecture.md`) | `duongmai31261028864-spec` | `AnnnieYang` | N/A | #7 |
| **T08** | Warehouse pick-route optimization & route output (`optimizeRoute()`, `routeLength()`, `printRoute()`) | `tranduy17042008-star` | `tthu53479-beep` | `docs/flowcharts/T08-pick-route.drawio.png` | TBD |
| **T09** | Full CLI integration in `src/main.cpp` (combining replenishment & route workflows) | `AnnnieYang` | `duongmai31261028864-spec` | N/A | TBD |
| **T10** | Automated & edge-case testing (`data/sample`, `data/full`, `data/edge`, `tests/`) | `tthu53479-beep` | `tranduy17042008-star` | N/A | TBD |
| **T11** | Presentation slides (`docs/slides.pdf`), final README polish & `final` release tag | `duongmai31261028864-spec` | `AnnnieYang` | N/A | TBD |

---

## Build & Run Instructions

### Prerequisites
- C++17 compatible compiler (`g++` 7.0 or later)

### Compile
From the repository root directory:
```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p7
```

### Run
```bash
./bin/p7 <data_folder> [store_id] [pick_list]
```

**Example using sample dataset:**
```bash
./bin/p7 data/sample S001 "P005,P001,P008"
```
- `<data_folder>` (required): Path to directory containing `products.csv`, `inventory.csv`, `sales_history.csv`, and `store_layout.csv`.
- `[store_id]` (optional, default: `S001`): Target store identifier.
- `[pick_list]` (optional, default: `P005,P001,P008`): Comma-separated list of product IDs to pick in the warehouse.

---

## Repository Structure

```text
smartretail-p7-group02/
├── .github/
│   └── pull_request_template.md
├── bin/                        # Compiled binaries (ignored by Git)
├── data/
│   ├── sample/                 # Small dataset for quick verification
│   ├── full/                   # Full dataset for performance/logic testing
│   └── edge/                   # Edge & dirty datasets for error-handling tests
├── docs/
│   ├── architecture.md         # System design, data structures, and algorithms
│   └── flowcharts/             # Draw.io flowcharts (.drawio.png) & pseudocode (.md)
├── src/
│   └── main.cpp                # Main C++17 source code
├── tests/                      # Test scripts and expected output checks
└── README.md
```

---

## AI Tools & References
- **Gemini:** Consulted as a reference for C++17 CSV validation patterns, pseudocode formatting, and Markdown documentation structure. All source code, flowcharts, and documentation were reviewed, adapted, and verified manually by the team members.