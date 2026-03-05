
```
g++ -O3 -mavx512f -o bench bench.cpp
```

```
zmm_fifo
  Time : 4402.34 ms  (4.4 ns/op)
  Check: 0x13f87eb4

native
  Time : 6191.26 ms  (6.2 ns/op)
  Check: 0x13f87eb4
```
