=# T06 Pseudocode: `comesBefore()`, `sortPlan()` & `printPlan()`

![Flowchart T06](T06-sort-plan.drawio.png)

## 1. `comesBefore(a, b)`
**Input:** Two `ReplenishmentPlan` records `a` and `b`  
**Output:** `bool` (`true` if `a` should appear before `b` in the report)

```text
FUNCTION comesBefore(a, b):
    prioA = statusPriority(a.status)   // STOCKOUT=1, URGENT=2, REORDER NOW=3, OK=4
    prioB = statusPriority(b.status)

    IF prioA != prioB THEN
        RETURN prioA < prioB
    END IF

    IF a.hasInfiniteCover != b.hasInfiniteCover THEN
        RETURN NOT a.hasInfiniteCover
    END IF

    IF NOT a.hasInfiniteCover AND NOT b.hasInfiniteCover THEN
        IF ABS(a.coverDays - b.coverDays) > 1e-9 THEN
            RETURN a.coverDays < b.coverDays
        END IF
    END IF

    RETURN a.productId < b.productId
END FUNCTION
```

## 2. `sortPlan(plans)` (Selection Sort)
**Input:** `plans` (reference to vector of `ReplenishmentPlan`)  
**Output:** `plans` sorted in-place by priority, cover days, and `productId`

```text
FUNCTION sortPlan(plans):
    n = LENGTH(plans)
    FOR i = 0 TO n - 2 DO
        minIdx = i
        FOR j = i + 1 TO n - 1 DO
            IF comesBefore(plans[j], plans[minIdx]) THEN
                minIdx = j
            END IF
        END FOR

        IF minIdx != i THEN
            SWAP(plans[i], plans[minIdx])
        END IF
    END FOR
END FUNCTION
```