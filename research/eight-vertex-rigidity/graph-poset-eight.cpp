#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

using Mask = std::uint32_t;
using Class = std::uint16_t;
constexpr Class unvisited = UINT16_MAX;
using Tables = std::array<std::array<Mask, 256>, 4>;

void census(int n) {
    std::vector<std::pair<int, int>> edges;
    std::vector index(n, std::vector<int>(n));
    for (int a = 0; a < n; ++a) {
        for (int b = a + 1; b < n; ++b) {
            index[a][b] = index[b][a] = static_cast<int>(edges.size());
            edges.emplace_back(a, b);
        }
    }
    std::vector<Tables> generators(n - 1);
    for (int i = 0; i + 1 < n; ++i) {
        auto swap = [i](int a) { return a == i ? i + 1 : a == i + 1 ? i : a; };
        for (std::size_t bit = 0; bit < edges.size(); ++bit) {
            const auto [a, b] = edges[bit];
            const Mask moved = Mask{1} << index[swap(a)][swap(b)];
            for (int byte = 0; byte < 256; ++byte) {
                if ((byte & (1 << (bit % 8))) != 0) generators[i][bit / 8][byte] |= moved;
            }
        }
    }

    const Mask universe = Mask{1} << edges.size();
    std::vector<Class> orbit(universe, unvisited);
    std::vector<Mask> reps;
    std::vector<Mask> queue;
    std::size_t visited = 0;
    for (Mask g = 0; g < universe; ++g) {
        if (orbit[g] != unvisited) continue;
        if (reps.size() >= unvisited) throw std::runtime_error("Class index overflow");
        const auto id = static_cast<Class>(reps.size());
        reps.push_back(g);
        orbit[g] = id;
        queue.assign(1, g);
        for (std::size_t next = 0; next < queue.size(); ++next) {
            const auto m = queue[next];
            for (const auto& table : generators) {
                const Mask image = table[0][m & 255] | table[1][(m >> 8) & 255] |
                    table[2][(m >> 16) & 255] | table[3][m >> 24];
                if (orbit[image] == unvisited) {
                    orbit[image] = id;
                    queue.push_back(image);
                } else if (orbit[image] != id) {
                    throw std::runtime_error("An adjacent swap crossed graph classes");
                }
            }
        }
        visited += queue.size();
    }
    if (visited != universe) throw std::runtime_error("Orbit enumeration did not cover the universe");

    const auto classes = reps.size();
    std::vector<std::vector<Class>> lower(classes), upper(classes);
    std::vector<int> color;
    std::size_t covers = 0;
    for (std::size_t j = 0; j < classes; ++j) {
        const Mask g = reps[j];
        color.push_back(std::popcount(g));
        for (Mask bits = g; bits; bits &= bits - 1) {
            lower[j].push_back(orbit[g ^ (Mask{1} << std::countr_zero(bits))]);
        }
        std::sort(lower[j].begin(), lower[j].end());
        lower[j].erase(std::unique(lower[j].begin(), lower[j].end()), lower[j].end());
        covers += lower[j].size();
        for (auto h : lower[j]) upper[h].push_back(static_cast<Class>(j));
    }

    std::cout << "n=" << n << " labeled=" << visited << " classes=" << classes << " covers=" << covers;
    std::size_t cells = edges.size() + 1;
    for (int iteration = 1; ; ++iteration) {
        std::map<std::vector<int>, int> signatures;
        std::vector<int> next;
        for (std::size_t j = 0; j < classes; ++j) {
            std::vector<int> key{color[j]};
            for (const auto* neighbors : {&lower[j], &upper[j]}) {
                std::vector<int> part;
                for (auto h : *neighbors) part.push_back(color[h]);
                std::sort(part.begin(), part.end());
                key.insert(key.end(), part.begin(), part.end());
                key.push_back(-1);
            }
            auto found = signatures.emplace(key, static_cast<int>(signatures.size()));
            next.push_back(found.first->second);
        }
        const auto refined = signatures.size();
        if (refined < cells) throw std::runtime_error("Refinement merged color classes");
        std::cout << " round" << iteration << "=" << refined;
        if (refined == classes || refined == cells) {
            std::cout << (refined == classes ? " (all classes separated)" : " (stable partition)") << '\n';
            break;
        }
        cells = refined;
        color = std::move(next);
    }
}

int main() {
    for (int n : {4, 5, 6, 7, 8}) census(n);
}
