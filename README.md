# multichain-address-cpp

Zero-dependency C++17 header-only library for validating multi-chain cryptocurrency wallet address formats and checking memo/destination-tag requirements.

## Usage

```cpp
#include <multichain/address_validator.hpp>

bool ok = multichain::is_valid_address("eth", "0xd8dA6BF26964aF9D7eEd9e03E53415D37aA96045");
bool needs_memo = multichain::is_memo_required("xrp");
```

## Documentation

- [VeerSwap Wrong-Network & Memo Guide](https://veerswap.com/guides/wrong-network)

## License

MIT
