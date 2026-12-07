
# T14 – Route Extension

## 1. Greedy Route Algorithm

**Purpose:** Find a picking route by selecting the nearest remaining product shelf at each step.

### Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Read pick list and shelves]
    B --> C[Keep products with valid shelf mappings]
    C --> D[Set current position to entrance 0,0]
    D --> E{All products visited?}
    E -- Yes --> F[Return Greedy Route]
    E -- No --> G[Find nearest unvisited shelf]
    G --> H{Equal distance?}
    H -- Yes --> I[Choose smaller product_id]
    H -- No --> J[Choose nearest product]
    I --> K[Mark product as visited]
    J --> K
    K --> L[Update current position]
    L --> E
    F --> M([End])
```

## 2. Optimal Route Algorithm

**Purpose:** Find the shortest possible picking route by generating all possible product orders recursively.

**Constraint:** Optimal Route only runs when there are at most 8 valid products.

### Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Read pick list and shelves]
    B --> C[Keep products with valid shelf mappings]
    C --> D{Number of valid products <= 8?}
    D -- No --> E[Skip Optimal Route]
    D -- Yes --> F[Initialize best distance to infinity]
    F --> G[Generate product permutations recursively]
    G --> H[Calculate route distance from entrance 0,0]
    H --> I{All products visited?}
    I -- No --> G
    I -- Yes --> J{Distance smaller than best?}
    J -- Yes --> K[Update best distance and route]
    J -- No --> L[Continue searching]
    K --> L
    L --> M{All permutations checked?}
    M -- No --> G
    M -- Yes --> N[Return shortest route]
    E --> O([End])
    N --> O
```

## 3. Distance Calculation

The route starts at the entrance `(0,0)`.

Distance between two positions is calculated using:

`stepsBetween(aisleA, posA, aisleB, posB)`

The total route distance is the sum of distances between consecutive positions.

## 4. Test Results

| Test | Input | Expected Result | Actual Result |
|---|---|---|---|
| Sample | 3 products | Both algorithms return a route | Greedy: 50, Optimal: 50 |
| Dirty | Invalid data, no valid shelves | Empty routes, distance 0 | Both routes empty, distance 0 |
| Empty | No products or shelves | Empty routes, distance 0 | Both routes empty, distance 0 |
| Full | 9 products | Optimal is skipped | Skipped as expected |
| Full | 8 products | Optimal runs normally | Optimal distance: 64 |

## 5. Complexity

- **Greedy Route:** Approximately O(n²), where n is the number of valid products.
- **Optimal Route:** O(n! × n) due to recursive permutation generation and route distance calculation.
- Optimal Route is limited to 8 valid products to keep the search manageable.
