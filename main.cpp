
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <random>
#include <optional>

using namespace sf;
using namespace std;

int main()
{
    // Solo project

    // Create window
    VideoMode vm({1920u, 1080u});
    RenderWindow window(vm, "Chaos Game!!", Style::Default);

    // Store vertices and generated points
    vector<Vector2f> vertices;
    vector<Vector2f> points;

    // Random number generator
    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<int> randomVertex(0, 2);

    // Load font
    Font font;

    if (!font.openFromFile("arial.ttf"))
    {
        cout << "Could not load font!" << endl;
        return 1;
    }

    // Instructions
    Text instructions(font);
    instructions.setCharacterSize(24);
    instructions.setFillColor(Color::White);
    instructions.setPosition({20.f, 20.f});

    instructions.setString(
        "Click 3 points to create a triangle.\n"
        "Click a 4th point to start the algorithm.\n"
        "Press R to restart."
    );

    // Shape for generated points
    CircleShape pointShape(2);
    pointShape.setFillColor(Color::Green);

    while (window.isOpen())
    {
        // Handle player input

        while (const optional<Event> event = window.pollEvent())
        {
            // Close window
            if (event->is<Event::Closed>())
            {
                window.close();
            }

            // Handle keyboard input
            if (const auto* keyPressed =
                    event->getIf<Event::KeyPressed>())
            {
                if (keyPressed->code == Keyboard::Key::Escape)
                {
                    window.close();
                }

                // Restart game
                if (keyPressed->code == Keyboard::Key::R)
                {
                    vertices.clear();
                    points.clear();

                    instructions.setString(
                        "Click 3 points to create a triangle.\n"
                        "Click a 4th point to start the algorithm.\n"
                        "Press R to restart."
                    );

                    cout << "Game restarted!" << endl;
                }
            }

            // Handle mouse clicks
            if (const auto* mousePressed =
                    event->getIf<Event::MouseButtonPressed>())
            {
                if (mousePressed->button == Mouse::Button::Left)
                {
                    Vector2f mousePosition(
                        static_cast<float>(mousePressed->position.x),
                        static_cast<float>(mousePressed->position.y)
                    );

                    // First 3 clicks create triangle vertices
                    if (vertices.size() < 3)
                    {
                        vertices.push_back(mousePosition);

                        cout << "Vertex added: "
                             << vertices.size() << endl;

                        if (vertices.size() < 3)
                        {
                            instructions.setString(
                                "Select 3 triangle vertices.\n"
                                "Vertices selected: " +
                                to_string(vertices.size()) +
                                "\nPress R to restart."
                            );
                        }
                        else
                        {
                            instructions.setString(
                                "Triangle created!\n"
                                "Click a 4th point to start.\n"
                                "Press R to restart."
                            );
                        }
                    }

                    // Fourth click starts algorithm
                    else if (points.empty())
                    {
                        points.push_back(mousePosition);

                        instructions.setString(
                            "Chaos Game is running!\n"
                            "Press R to restart."
                        );

                        cout << "Starting point selected!" << endl;
                    }
                }
            }
        }

        // Update

        if (vertices.size() == 3 && !points.empty())
        {
            // Generate 500 points every frame
            for (int i = 0; i < 500; i++)
            {
                // Select random vertex
                int selectedVertex = randomVertex(generator);

                // Get last generated point
                Vector2f lastPoint = points.back();

                // Calculate midpoint
                Vector2f newPoint;

                newPoint.x =
                    (lastPoint.x + vertices[selectedVertex].x) / 2.0f;

                newPoint.y =
                    (lastPoint.y + vertices[selectedVertex].y) / 2.0f;

                // Store generated point
                points.push_back(newPoint);
            }
        }

        // Draw

        window.clear(Color::Black);

        // Draw triangle vertices
        for (size_t i = 0; i < vertices.size(); i++)
        {
            RectangleShape rect({10.f, 10.f});

            rect.setPosition(vertices[i]);
            rect.setFillColor(Color::Blue);

            window.draw(rect);
        }

        // Draw generated points
        for (size_t i = 0; i < points.size(); i++)
        {
            pointShape.setPosition(points[i]);
            window.draw(pointShape);
        }

        // Display instructions
        window.draw(instructions);

        window.display();
    }

    return 0;
}
