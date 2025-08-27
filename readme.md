# Codeforces Round 1045-E Visualizer
This project visualize the working process of Codeforces Round 1045 [Problem E (Power Boxes)](https://codeforces.com/contest/2134/problem/E)
![Example](docs/example.png)

The first row represent jumps required.<br>
The second row represent current condition.<br>
The third row represent original/answer condition.

## Controls

- On web version, give enough inputs, then disable input mode
- On .exe version, give enough inputs, then it will run by itself

## Live Demo

[Web Demo](https://gnulut.github.io/codeforces-2134-e/)

## Download (Windows)

[Docs](docs)

## Building
### Build Requirement
- C++ Compiler (Recommended C++20 and newer)
- git
- cmake (Recommended cmake 3.16)

### Build commands

```shell
# You need to clone with submodules, otherwise SDL will not download.
git clone https://github.com/Gnulut/codeforces-2134-e --depth=1 --recurse-submodules
cd codeforces-2134-e
cmake -S . -B build
cmake --build build
```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
---

*Made with SDL3 and C++*