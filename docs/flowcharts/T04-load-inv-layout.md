# T04 - Load Inventory & Store Layout (`loadInventory`, `loadStoreLayout`)

## Input
* `loadInventory`: `path` (`string` - path to `inventory.csv`), `products` (`const vector<Product>&`), `inventory` (`vector<InventoryItem>&` to populate).
* `loadStoreLayout`: `path` (`string` - path to `store_layout.csv`), `products` (`const vector<Product>&`), `shelves` (`vector<Shelf>&` to populate).

## Output
* Returns `bool` (`true` if the file opens and finishes reading, `false` if the file cannot be opened).
* Populates `inventory` / `shelves` with valid records while skipping invalid or duplicate rows and printing warnings with line numbers to `std::cerr`.

## Flowchart

![Flowchart](T04-load-inv-layout.drawio.png)

## Pseudocode

### Function 1: `loadInventory(path, products, inventory)`
```text
FUNCTION loadInventory(path, products, inventory)
    OPEN file at path
    IF NOT file.is_open() THEN
        PRINT error message to std::cerr
        RETURN false
    END IF

    IF NOT getline(file, headerLine) THEN
        CLOSE file
        RETURN true
    END IF

    lineNum <- 1
    WHILE getline(file, line) DO
        lineNum <- lineNum + 1
        IF line is empty THEN
            CONTINUE
        END IF

        SPLIT line by ',' into tokens (trim whitespace)
        IF tokens.size() != 3 THEN
            PRINT warning (invalid column count at lineNum) to std::cerr
            CONTINUE
        END IF

        storeId <- tokens[0]
        productId <- tokens[1]
        stockStr <- tokens[2]

        IF storeId is empty OR productId is empty THEN
            PRINT warning (empty ID at lineNum) to std::cerr
            CONTINUE
        END IF

        TRY
            stock <- stoi(stockStr) (verify entire string is parsed)
        CATCH exception
            PRINT warning (non-integer stock at lineNum) to std::cerr
            CONTINUE
        END TRY

        IF stock < 0 THEN
            PRINT warning (negative stock at lineNum) to std::cerr
            CONTINUE
        END IF

        IF productId NOT found in products THEN
            PRINT warning (unknown product_id at lineNum) to std::cerr
            CONTINUE
        END IF

        IF (storeId, productId) already exists in inventory THEN
            PRINT warning (duplicate key at lineNum) to std::cerr
            CONTINUE
        END IF

        inventory.push_back(InventoryItem{storeId, productId, stock})
    END WHILE

    CLOSE file
    RETURN true
END FUNCTION
```

### Function 2: `loadStoreLayout(path, products, shelves)`
```FUNCTION loadStoreLayout(path, products, shelves)
    OPEN file at path
    IF NOT file.is_open() THEN
        PRINT error message to std::cerr
        RETURN false
    END IF

    IF NOT getline(file, headerLine) THEN
        CLOSE file
        RETURN true
    END IF

    lineNum <- 1
    WHILE getline(file, line) DO
        lineNum <- lineNum + 1
        IF line is empty THEN
            CONTINUE
        END IF

        SPLIT line by ',' into tokens (trim whitespace)
        IF tokens.size() != 3 THEN
            PRINT warning (invalid column count at lineNum) to std::cerr
            CONTINUE
        END IF

        productId <- tokens[0]
        aisleStr <- tokens[1]
        posStr <- tokens[2]

        IF productId is empty THEN
            PRINT warning (empty product_id at lineNum) to std::cerr
            CONTINUE
        END IF

        TRY
            aisle <- stoi(aisleStr) (verify entire string is parsed)
            position <- stoi(posStr) (verify entire string is parsed)
        CATCH exception
            PRINT warning (non-integer coordinate at lineNum) to std::cerr
            CONTINUE
        END TRY

        IF aisle < 1 OR position < 1 THEN
            PRINT warning (invalid shelf coordinates at lineNum) to std::cerr
            CONTINUE
        END IF

        IF productId NOT found in products THEN
            PRINT warning (unknown product_id at lineNum) to std::cerr
            CONTINUE
        END IF

        IF productId already exists in shelves THEN
            PRINT warning (duplicate product_id at lineNum) to std::cerr
            CONTINUE
        END IF

        shelves.push_back(Shelf{productId, aisle, position})
    END WHILE

    CLOSE file
    RETURN true
END FUNCTION