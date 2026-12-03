# T02 - Load Products & Sales History (`loadProducts`, `loadSalesHistory`)

Input: `path` (string), `products` (vector<Product>), `sales` (vector<SalesRecord>).  
Output: `bool` (`true` if file opened successfully, `false` otherwise).

![Flowchart T02](T02-load-sales.drawio.png)

## Pseudocode
```text
FUNCTION loadSalesHistory(path, products, sales)
    OPEN file at path
    IF NOT file.is_open() THEN
        PRINT "Error: Cannot open " + path TO cerr
        RETURN false
    END IF

    READ header line
    lineNum = 1
    WHILE getline(file, line) DO
        lineNum = lineNum + 1
        SPLIT line by ',' into cols
        IF cols.size() != 4 THEN
            PRINT warning with lineNum TO cerr
            CONTINUE
        END IF
        IF NOT isValidDate(cols[0]) OR NOT productExists(products, cols[2]) OR isDuplicateSale(sales, cols[0], cols[1], cols[2]) THEN
            PRINT warning with lineNum TO cerr
            CONTINUE
        END IF
        PARSE units = stoi(cols[3])
        IF units < 0 THEN
            PRINT warning with lineNum TO cerr
            CONTINUE
        END IF
        APPEND SalesRecord{cols[0], cols[1], cols[2], units} TO sales
    END WHILE

    CLOSE file
    RETURN true
END FUNCTION
