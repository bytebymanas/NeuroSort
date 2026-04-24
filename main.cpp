#include "SortingEngine.h"
#include "DataLoader.h"
#include "Visualizer.h"
#include "AnimatedSorter.h"
#include "HUD.h"
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <SFML/Graphics.hpp>

namespace {

std::filesystem::path resolveResourcePath(const std::string& executablePath,
                                          const std::string& resourceName) {
    const std::filesystem::path requested(resourceName);
    const std::filesystem::path executableDir =
        std::filesystem::absolute(std::filesystem::path(executablePath)).parent_path();

    if (requested.is_absolute() && std::filesystem::exists(requested)) {
        return requested;
    }

    if (std::filesystem::exists(requested)) {
        return requested;
    }

    const std::filesystem::path localCopy = executableDir / requested;
    if (std::filesystem::exists(localCopy)) {
        return localCopy;
    }

    const std::filesystem::path parentCopy = executableDir.parent_path() / requested;
    if (std::filesystem::exists(parentCopy)) {
        return parentCopy;
    }

    return requested;
}

} // namespace

struct AlgoInfo {
    std::string name;
    bool stable;
    std::function<Metrics(std::vector<int>&)> benchFn;
};

int main(int argc, char* argv[]) {
    const std::string executablePath = (argc > 0) ? argv[0] : "./SmartSortingStudio";
    const std::string dataArgument = (argc > 1) ? argv[1] : "data.csv";

    const auto dataPath = resolveResourcePath(executablePath, dataArgument);
    auto original = loadCSV(dataPath.string());
    if (original.empty()) {
        std::cerr << "Failed to load dataset: " << dataPath << '\n';
        return 1;
    }

    // Algorithm table
    const AlgoInfo algos[3] = {
        {"QUICK SORT", false, SortingEngine::quickSort},
        {"MERGE SORT", true,  SortingEngine::mergeSort},
        {"HEAP SORT",  false, SortingEngine::heapSort},
    };

    // ── SFML Window ────────────────────────────────────────────────────
    sf::RenderWindow window(sf::VideoMode({1024u, 640u}), "Smart Sorting Studio",
                            sf::Style::Close | sf::Style::Titlebar);
    window.setFramerateLimit(60);

    Visualizer viz;
    viz.setData(original);

    AnimatedSorter sorter(window, viz);
    sorter.setDelay(30);

    // ── HUD ────────────────────────────────────────────────────────────
    HUD hud;
    const auto fontPath = resolveResourcePath(executablePath, "sansation.ttf");
    if (!hud.load(fontPath.string())) {
        std::cerr << "Failed to load font: " << fontPath << '\n';
        return 1;
    }
    hud.setElementCount(static_cast<int>(original.size()));
    hud.setSpeed(sorter.getDelay());
    hud.setAlgorithm(algos[0].name);
    hud.setStatus("READY");
    sorter.setHUD(&hud);

    int selectedAlgo = 0;
    bool sorting = false;

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
                     keyPressed != nullptr && !sorting) {
                // ── Algorithm selection ─────────────────────────────────
                if (keyPressed->code == sf::Keyboard::Key::Num1) {
                    selectedAlgo = 0;
                    hud.setAlgorithm(algos[0].name);
                    hud.setStatus("READY");
                    hud.clearMetrics();
                    hud.clearComparison();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Num2) {
                    selectedAlgo = 1;
                    hud.setAlgorithm(algos[1].name);
                    hud.setStatus("READY");
                    hud.clearMetrics();
                    hud.clearComparison();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Num3) {
                    selectedAlgo = 2;
                    hud.setAlgorithm(algos[2].name);
                    hud.setStatus("READY");
                    hud.clearMetrics();
                    hud.clearComparison();
                }
                // ── ENTER to start single sort ─────────────────────────
                else if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    sorting = true;
                    viz.setData(original);
                    viz.clearHighlights();
                    hud.clearMetrics();
                    hud.clearComparison();
                    hud.setStatus("SORTING...");

                    window.clear(sf::Color(18, 18, 28));
                    viz.draw(window);
                    hud.draw(window);
                    window.display();

                    auto benchCopy = original;
                    Metrics m = algos[selectedAlgo].benchFn(benchCopy);

                    if (selectedAlgo == 0)      sorter.quickSort();
                    else if (selectedAlgo == 1) sorter.mergeSort();
                    else                        sorter.heapSort();

                    if (!sorter.wasCancelled()) {
                        hud.setStatus("DONE");
                        hud.setMetrics(m.timeMs, m.comps, m.swaps,
                                       algos[selectedAlgo].stable);
                    } else {
                        hud.setStatus("CANCELLED");
                    }
                    sorting = false;
                }
                // ── [C] Compare all algorithms ─────────────────────────
                else if (keyPressed->code == sf::Keyboard::Key::C) {
                    sorting = true;
                    hud.clearMetrics();
                    hud.clearComparison();
                    hud.setStatus("COMPARING...");

                    window.clear(sf::Color(18, 18, 28));
                    viz.draw(window);
                    hud.draw(window);
                    window.display();

                    // Benchmark all algorithms on copies of the same data
                    std::vector<CompResult> compResults;
                    double bestTime = 1e18;
                    int bestIdx = 0;

                    for (int i = 0; i < 3; ++i) {
                        auto copy = original;
                        Metrics m = algos[i].benchFn(copy);
                        compResults.push_back({
                            algos[i].name, m.timeMs, m.comps, m.swaps,
                            algos[i].stable, false
                        });
                        if (m.timeMs < bestTime) {
                            bestTime = m.timeMs;
                            bestIdx = i;
                        }
                    }
                    compResults[bestIdx].fastest = true;

                    hud.setStatus("DONE");
                    hud.setComparisonResults(compResults);
                    sorting = false;
                }
                // ── Reset ──────────────────────────────────────────────
                else if (keyPressed->code == sf::Keyboard::Key::R) {
                    viz.setData(original);
                    viz.clearHighlights();
                    hud.setStatus("READY");
                    hud.clearMetrics();
                    hud.clearComparison();
                }
                // ── Speed controls ─────────────────────────────────────
                else if (keyPressed->code == sf::Keyboard::Key::Equal) {
                    int d = sorter.getDelay() - 5;
                    sorter.setDelay(d < 1 ? 1 : d);
                    hud.setSpeed(sorter.getDelay());
                }
                else if (keyPressed->code == sf::Keyboard::Key::Hyphen) {
                    sorter.setDelay(sorter.getDelay() + 5);
                    hud.setSpeed(sorter.getDelay());
                }
            }
        }

        window.clear(sf::Color(18, 18, 28));
        viz.draw(window);
        hud.draw(window);
        window.display();
    }

    return 0;
}
