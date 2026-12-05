# T07 – Recursive Shelf Search & Route

## 1. binarySearchShelf()

**Purpose:** Recursively search for a product in a shelf list sorted by `product_id`.

**Pseudocode:**
```text
FUNCTION binarySearchShelf(shelves, productId, left, right)
    IF left > right
        RETURN -1
    END IF

    mid = left + (right - left) / 2

    IF shelves[mid].productId == productId
        RETURN mid
    ELSE IF shelves[mid].productId < productId
        RETURN binarySearchShelf(shelves, productId, mid + 1, right)
    ELSE
        RETURN binarySearchShelf(shelves, productId, left, mid - 1)
    END IF
END FUNCTION
```

## 2. findShelf()

**Purpose:** Find a product's shelf and return its information.

**Pseudocode:**
```text
FUNCTION findShelf(shelves, productId, result)
    index = binarySearchShelf(shelves, productId, 0, size(shelves) - 1)

    IF index == -1
        RETURN false
    END IF

    result = shelves[index]
    RETURN true
END FUNCTION
```

## 3. routeLength()

**Purpose:** Calculate the total distance from the entrance through all products with assigned shelves.

**Pseudocode:**
```text
FUNCTION routeLength(pickList, shelves)
    totalDistance = 0
    currentAisle = 0
    currentPosition = 0

    FOR EACH productId IN pickList
        IF findShelf(shelves, productId, shelf) == false
            CONTINUE
        END IF

        totalDistance += stepsBetween(
            currentAisle, currentPosition,
            shelf.aisle, shelf.position
        )

        currentAisle = shelf.aisle
        currentPosition = shelf.position
    END FOR

    RETURN totalDistance
END FUNCTION
```

## 4. printRoute()

**Purpose:** Display the picking route, report products without assigned shelves, and show the total route length.

**Pseudocode:**
```text
FUNCTION printRoute(pickList, shelves)
    currentAisle = 0
    currentPosition = 0

    PRINT "ENTRANCE (0,0)"

    FOR EACH productId IN pickList
        IF findShelf(shelves, productId, shelf) == false
            PRINT warning that productId has no assigned shelf
            CONTINUE
        END IF

        distance = stepsBetween(
            currentAisle, currentPosition,
            shelf.aisle, shelf.position
        )

        PRINT productId and shelf location
        currentAisle = shelf.aisle
        currentPosition = shelf.position
    END FOR

    PRINT routeLength(pickList, shelves)
END FUNCTION
```

## Notes
- The shelf list must be sorted by `product_id` in ascending order before binary search.
- The route starts at ENTRANCE `(0,0)`.
- Products without assigned shelves are reported and skipped.
- Distance is calculated using `stepsBetween()`.