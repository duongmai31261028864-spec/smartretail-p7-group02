$readme = @'
# SmartRetail — Inventory & Replenishment Analytics Engine (P7 — Group 02)

## 1. Team Members
| Role | Name | GitHub Username |
|---|---|---|
| Team Leader & Integration | Anh Duong | `@duongmai31261028864-spec` |
| Member | Anh Thư | `@tthu53479-beep` |
| Member | Mai Thuyen | `@AnnnieYang` |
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

## 3. Build & Run Instructions
| Step | Command | Purpose |
|---|---|---|
| Compile Main App | `g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o smartretail` | Build executable with strict C++17 compiler warnings enabled |
| Run Sample Data | `./smartretail data/sample` | Execute CLI analytics against baseline dataset |
| Compile & Run Tests | `g++ -std=c++17 -Wall -Wextra -Iinclude src/analytics.cpp src/csv_parser.cpp tests/test_runner.cpp -o test_runner && ./test_runner` | Run automated unit test suite |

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

## 6. Out of Scope
| Excluded Feature | Description |
|---|---|
| Live POS / API Sync | Real-time POS database connections or REST API integrations. |
| ML Forecasting & Multi-Echelon | Machine-learning-based seasonal forecasting (ARIMA/Prophet) or multi-echelon warehouse routing. |
| Web / Desktop GUI | Graphical User Interface (GUI) or web dashboard frontend. |

## 7. AI Tools & AI-Assisted Code Disclosure
| AI Tool | Scope of Usage | Affected Files / Tasks | Human Verification & Modification |
|---|---|---|---|
| Google Gemini / ChatGPT | Boilerplate C++17 function scaffolding, edge-case test scenario brainstorming, algorithm pseudocode formatting, and `README.md` structure organization. | `src/*.cpp`, `tests/test_runner.cpp`, `docs/flowcharts/*.md`, `README.md` | Every generated code snippet, formula (`dailyDemand`, `reorderPoint`, `orderQuantity`, `replStatus`), test assertion, and documentation table was manually reviewed, compiled with `-Wall -Wextra`, and verified against `data/sample` expected outputs by the team. |
'@
$readme | Set-Content README.md -Encoding UTF8
git add README.md
git commit -m "Add Reviewer column to Task Assignment Table in README.md"
git push