# T09 - Stock & Shelf Utilities (`sortShelvesById`, `getStockByProduct`)

## Input
* `sortShelvesById`: `shelves` (`vector<Shelf>&` - list of shelf locations loaded from `store_layout.csv`).
* `getStockByProduct`: `inventory` (`const vector<InventoryItem>&`), `storeId` (`const string&`), `productId` (`const string&`).

## Output
* `sortShelvesById`: `void` — sorts `shelves` in-place in ascending order of `productId` using Selection Sort so binary search in T07 works properly.
* `getStockByProduct`: `int` — returns the `stock` quantity matching both `storeId` and `productId`, or `0` if no matching record exists.

## Flowchart

![Flowchart T09](T09-stock-shelf-utils.drawio.png)

## Pseudocode

### Function 1: `sortShelvesById(shelves)`
```text
FUNCTION sortShelvesById(shelves)
    n <- LENGTH(shelves)
    FOR i <- 0 TO n - 2 DO
        minIdx <- i
        FOR j <- i + 1 TO n - 1 DO
            IF shelves[j].productId < shelves[minIdx].productId THEN
                minIdx <- j
            END IF
        END FOR
        IF minIdx != i THEN
            SWAP shelves[i] AND shelves[minIdx]
        END IF
    END FOR
END FUNCTION
```

### Function 2: `getStockByProduct(inventory, storeId, productId)`
```text
FUNCTION getStockByProduct(inventory, storeId, productId)
    FOR i <- 0 TO LENGTH(inventory) - 1 DO
        IF inventory[i].storeId == storeId AND inventory[i].productId == productId THEN
            RETURN inventory[i].stock
        END IF
    END FOR
    RETURN 0
END FUNCTION
```