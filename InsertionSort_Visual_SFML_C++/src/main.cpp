#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <numeric>
#include <random>
#include <algorithm>
#include <chrono>
#include <thread>

// update_view and draw_state functions are unchanged.
void draw_state(std::vector<int>& v,sf::RenderWindow& window, int red, int blue){
    window.clear(sf::Color::White);
    //scale_factor to make the bar line touch top
    float win_height = window.getView().getSize().y;
    float win_width = window.getView().getSize().x;

    float bar_width = win_width / static_cast<float>(v.size());

    for(size_t i = 0; i < v.size(); i++){
        float bar_height = (static_cast<float>(v[i]) / static_cast<float>(v.size())) * win_height;

        sf::RectangleShape rect(sf::Vector2f(bar_width, bar_height));
        rect.setPosition({static_cast<float>(i) * bar_width, win_height - bar_height});
        // Use the indices to color the bars being compared
        if (i == red) {
            rect.setFillColor(sf::Color::Red);
        } else if (i == blue) {
            rect.setFillColor(sf::Color::Blue);
        } else {
            rect.setFillColor(sf::Color::Green);
        }

        window.draw(rect);
    }
}
int main()
{
    //assigning window dimension
    const unsigned int window_width = 1024;
    const unsigned int window_height = 512;
    sf::RenderWindow window(sf::VideoMode({window_width, window_height}), "Sorting Visual!");
    window.setFramerateLimit(60);

    //fixed-view
    sf::View fixed_view(sf::FloatRect{{0.f, 0.f}, {(float)window_width, (float)window_height}});

    //creating screen width size array---- and assigning value from 1 to n ----
    std::vector<int> v(window_width);
    int arr_size = v.size();
    std::iota(v.begin(), v.end(), 1);

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(v.begin(), v.end(), g);

    // --- New variables for batching draw calls ---
    const int DRAW_INTERVAL = 220; // Draw every n swaps. Increase for more speed.
    int swap_counter = 0;

    //sorting algo-----
    bool sorting_complete = false;
    for(int i = 1; i < arr_size; i++){
        int key = v[i];
        int j = i - 1;
        //allow to close window
        while (const std::optional event = window.pollEvent())
        {
        if (event->is<sf::Event::Closed>())
            window.close();
        if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            // Update the view to the new size of the window
            fixed_view.setSize({static_cast<float>(resized->size.x), static_cast<float>(resized->size.y)});
            fixed_view.setCenter({static_cast<float>(resized->size.x) / 2.f, static_cast<float>(resized->size.y) / 2.f});
            }
        }

            while (j >= 0 && v[j] > key) {
                v[j + 1] = v[j];
                j = j - 1;
                swap_counter++;
            }
            v[j + 1] = key;
            // Only draw when the counter reaches the interval
            if (swap_counter >= DRAW_INTERVAL) {
                window.setView(fixed_view);
                draw_state(v, window, i, j);
                window.display();
                swap_counter = 0; // Reset the counter
            }
        
        
    }
    sorting_complete = true;

    //window opened
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }    
        

        // Draw the final, sorted state
        if (sorting_complete) {
            window.setView(fixed_view);
            draw_state(v, window, -1, -1); // -1 to not highlight any bars
            window.display();
        }
    }
}