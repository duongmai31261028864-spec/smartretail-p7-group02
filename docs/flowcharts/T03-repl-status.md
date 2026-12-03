
# T03 - Core Function: replStatus(stock, rop)

## 1. Function Description

Function name: `replStatus(int stock, double rop)`

Inputs:
- `stock`: Current stock quantity (integer, >= 0).
- `rop`: Reorder point (double, >= 0).

Output:
- `string`: "STOCKOUT", "URGENT", "REORDER NOW", or "OK".

## 2. Flowchart

![Flowchart T03](T03-repl-status.drawio.png)

## 3. Pseudocode

```text
FUNCTION replStatus(stock, rop)

    IF stock == 0 THEN
        RETURN "STOCKOUT"

    ELSE IF stock < rop / 2.0 THEN
        RETURN "URGENT"

    ELSE IF stock <= rop THEN
        RETURN "REORDER NOW"

    ELSE
        RETURN "OK"

    END IF

END FUNCTION
```
