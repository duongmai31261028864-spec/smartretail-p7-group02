# Task T03 - Replenishment Status & Inventory Metrics

- **Functions:** dailyDemand(), reorderPoint(), orderQuantity(), replStatus()
- **Draw.io Flowchart:** docs/flowcharts/T03-repl-status.drawio.png (source: docs/flowcharts/T03-repl-status.drawio)

## Pseudocode

FUNCTION dailyDemand(sales, storeId, productId):
    filtered <- empty list
    FOR EACH rec IN sales:
        IF rec.storeId == storeId AND rec.productId == productId:
            APPEND rec TO filtered
    SORT filtered BY date ASCENDING
    IF filtered IS EMPTY:
        RETURN 0.0
    window <- last min(7, length(filtered)) elements of filtered
    totalUnits <- sum of unitsSold in window
    RETURN totalUnits / length(window)
END FUNCTION

FUNCTION reorderPoint(avgDailyDemand, leadTime, safetyDays):
    RETURN avgDailyDemand * (leadTime + safetyDays)
END FUNCTION

FUNCTION orderQuantity(stock, avgDailyDemand, leadTime, safetyDays, reviewPeriod):
    targetStock <- avgDailyDemand * (leadTime + safetyDays + reviewPeriod)
    needed <- targetStock - stock
    IF needed <= 0.0:
        RETURN 0
    RETURN CEIL(needed)
END FUNCTION

FUNCTION replStatus(stock, rop):
    IF stock == 0:
        RETURN "STOCKOUT"
    IF stock < rop / 2.0:
        RETURN "URGENT"
    IF stock <= rop:
        RETURN "REORDER NOW"
    RETURN "OK"
END FUNCTION
