# arrayND

Lightweight, header-only N-dimensional arrays for C++20.

The number of dimensions is a template parameter, and elements are accessed with
natural `a(i, j, k)` syntax. Data is held in a single contiguous block, in either
column-major or row-major order.

## Headers

Each header is standalone, so include only the one you need. Everything is in the `cnd` namespace.

| Header | Class | Built on | Use it for |
| --- | --- | --- | --- |
| `vectorND.h` | `cnd::vectorND` | Wraps a `std::vector` | Grids with ghost (halo) cells, and raw access through `data()` |
| `valarrayND.h` | `cnd::valarrayND` | Inherits from `std::valarray` | Element-wise maths on whole arrays |

## Usage

Copy the header into your project.

### vectorND

```cpp
#include "vectorND.h"

// 4 x 5 array with 1 ghost cell on each side of every dimension
cnd::vectorND<double, 2> a(1, 4, 5);

a.setConstant(0.0);
a(0, 0)  = 1.0;    // first interior cell
a(-1, 0) = 2.0;    // ghost cell

a.dimension(0);    // 4, interior cells only
a.gdimension(0);   // 6, including ghost cells

// A different number of ghost cells in each dimension
cnd::vectorND<double, 2> b({4, 5}, {1, 2});
```

The first constructor argument is the number of ghost cells; use `0` for none.

### valarrayND

```cpp
#include "valarrayND.h"

cnd::valarrayND<double, 2> x(4, 5), y(4, 5);

x = 1.0;                      // set every element
x(2, 3) = 5.0;
y = std::sin(x) + 2.0 * x;    // element-wise, as with std::valarray
```

### Template parameters

Both classes take the same parameters:

```cpp
cnd::vectorND<T, ndims, layout, indexType> 
cnd::valarrayND<T, ndims, layout, indexType> 
```

| Parameter | Meaning | Default |
| --- | --- | --- |
| `T` | Element type | |
| `ndims` | Number of dimensions | |
| `layout` (optional) | `ColMajor` or `RowMajor`, from `vectorLayout` or `arrayLayout` respectively | `ColMajor` |
| `indexType` (optional) | Integer type used for dimensions and indices | `std::size_t` |



## How it works

Indices are converted to a position in the contiguous block. For a 3D array of size
`(n0, n1, n2)`:

- **Column-major:** `i + n0 * (j + n1 * k)`, so the first index varies fastest
- **Row-major:** `k + n2 * (j + n1 * i)`, so the last index varies fastest

Variadic templates and fold expressions generate this calculation for any number of
dimensions. 

In `vectorND`, ghost cells enlarge each dimension on both sides and indices are offset to
match. Interior cells always start at `0`, and ghost cells sit at `-1`, `-2`, … and from
`dimension(n)` upwards.

Indices are not bounds-checked.
