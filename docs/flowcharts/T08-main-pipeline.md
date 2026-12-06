
# T08 - Main Pipeline

## 1. Objective
Integrate all modules into the main program and execute the complete SmartRetail workflow.

## 2. Main Process

1. Receive the data directory from command-line arguments.
2. Initialize the store ID and pick list.
3. Load product data.
4. Load sales history.
5. Load inventory data.
6. Load store layout.
7. Calculate demand, reorder point (ROP), and inventory status.
8. Generate the replenishment plan.
9. Sort the replenishment plan by priority.
10. Print the replenishment table.
11. Calculate the picking route.
12. Print the picking route and total route length.

## 3. Expected Output
- Number of products requiring replenishment.
- Total quantity to order.
- Inventory status and urgent items.
- Picking route and total route length.

## 4. Modules Integrated
- T02: Product and sales data loading.
- T03: Demand, ROP, and inventory status.
- T04: Inventory and store layout loading.
- T05: Picking list and route calculation.
- T06: Replenishment plan sorting and printing.
- T07: Shelf searching and route calculation.
- T08: Main pipeline integration.
