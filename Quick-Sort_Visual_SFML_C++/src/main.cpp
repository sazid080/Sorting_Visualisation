#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <numeric>
#include <random>
#include <algorithm>
#include <chrono>
#include <thread>
#include <optional>

// --- Function Prototypes ---
void quickSort_visualized(std::vector<int>& v, int low, int high, sf::RenderWindow& window, const sf::View& view, int& swap_counter, const int DRAW_INTERVAL);
int partition_visualized(std::vector<int>& v, int low, int high, sf::RenderWindow& window, const sf::View& view, int& swap_counter, const int DRAW_INTERVAL);
void draw_state(std::vector<int>& v, sf::RenderWindow& window, const sf::View& view, int red, int blue);
void handle_events(sf::RenderWindow& window);

void draw_state(std::vector<int>& v, sf::RenderWindow& window, const sf::View& view, int red, int blue) {
    window.setView(view);
    window.clear(sf::Color::Black); 

    // Use the view's size for calculations, not the window's direct size
    float view_height = view.getSize().y;
    float view_width = view.getSize().x;
    float bar_width = view_width / static_cast<float>(v.size());

    for (size_t i = 0; i < v.size(); i++) {
        float bar_height = (static_cast<float>(v[i]) / static_cast<float>(v.size())) * view_height;
        sf::RectangleShape rect(sf::Vector2f(bar_width, bar_height));
        rect.setPosition({static_cast<float>(i) * bar_width, view_height - bar_height});

        // Color the bars based on their role in the sort
        if ((int)i == red) {
            rect.setFillColor(sf::Color::Red);
        } else if ((int)i == blue) {
            rect.setFillColor(sf::Color::Blue);
        } else {
            rect.setFillColor(sf::Color::Green);
        }
        window.draw(rect);
    }
}

void handle_events(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
    }
}

int partition_visualized(std::vector<int>& v, int low, int high, sf::RenderWindow& window, const sf::View& view, int& swap_counter, const int DRAW_INTERVAL) {
    int pivot = v[high];
    int i = (low - 1);

    for (int j = low; j < high; j++) {
        handle_events(window);
        if (!window.isOpen()) return -1;

        if (v[j] < pivot) {
            i++;
            std::swap(v[i], v[j]);
            swap_counter++;

            if (swap_counter >= DRAW_INTERVAL) {
                draw_state(v, window, view, j, high);
                window.display();
                swap_counter = 0;
            }
        }
    }

    std::swap(v[i + 1], v[high]);
    
    draw_state(v, window, view, -1, i + 1);
    window.display();

    return (i + 1);
}

void quickSort_visualized(std::vector<int>& v, int low, int high, sf::RenderWindow& window, const sf::View& view, int& swap_counter, const int DRAW_INTERVAL) {
    if (low < high && window.isOpen()) {
        int pi = partition_visualized(v, low, high, window, view, swap_counter, DRAW_INTERVAL);

        if (pi != -1) {
            quickSort_visualized(v, low, pi - 1, window, view, swap_counter, DRAW_INTERVAL);
            quickSort_visualized(v, pi + 1, high, window, view, swap_counter, DRAW_INTERVAL);
        }
    }
}

void show_completion(std::vector<int>& v, sf::RenderWindow& window, const sf::View& view) {
    for (size_t i = 0; i < v.size() && window.isOpen(); ++i) {
        handle_events(window);
        draw_state(v, window, view, -1, -1);
        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    draw_state(v, window, view, -1, -1);
    window.display();
}


int main() {
    // --- Window and Vector Setup ---
    const unsigned int window_width = 1280;
    const unsigned int window_height = 720;
    sf::RenderWindow window(sf::VideoMode({window_width, window_height}), "Quick Sort Visualizer");
    window.setFramerateLimit(60);

    // --- Create the fixed view ---
    sf::View fixed_view(sf::FloatRect({0.f, 0.f}, {(float)window_width, (float)window_height}));

    std::vector<int> v(1000);
    std::iota(v.begin(), v.end(), 1);

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(v.begin(), v.end(), g);

    bool sorting_started = false;

    // --- Variables for batching draw calls ---
    const int DRAW_INTERVAL = 10;
    int swap_counter = 0;

    // --- Main Application Loop ---
    while (window.isOpen()) {
        handle_events(window);

        if (!sorting_started) {
            sorting_started = true;
            
            draw_state(v, window, fixed_view, -1, -1);
            window.display();
            std::this_thread::sleep_for(std::chrono::seconds(1));

            quickSort_visualized(v, 0, v.size() - 1, window, fixed_view, swap_counter, DRAW_INTERVAL);
            
            if (window.isOpen()) {
                show_completion(v, window, fixed_view);
            }
        }
    }

    return 0;
}
