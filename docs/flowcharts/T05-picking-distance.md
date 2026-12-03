# T05 – Pick List Parsing & Warehouse Distance

## 1. parsePickList(rawList)

**Input:** A comma-separated string containing product IDs.

**Output:** A `vector<string>` containing trimmed, non-empty product IDs.

### Flowchart

![Flowchart T05](T05-picking-distance.drawio.png)

### Pseudocode

```text
FUNCTION parsePickList(rawList)
    items = empty vector
    ss = stringstream(rawList)

    WHILE getline(ss, token, ',')
        Trim leading and trailing whitespace from token

        IF token is not empty
            items.push_back(token)
        END IF
    END WHILE

    RETURN items
END FUNCTION
```

## 2. stepsBetween(aisleA, posA, aisleB, posB)

**Input:** The aisle and position coordinates of two warehouse locations.

**Output:** The Manhattan distance in steps between the two locations.

### Pseudocode

```text
FUNCTION stepsBetween(aisleA, posA, aisleB, posB)
    RETURN abs(aisleA - aisleB) * 10 + abs(posA - posB)
END FUNCTION
```0