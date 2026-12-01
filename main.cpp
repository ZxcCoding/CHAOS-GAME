/*
    CHAOS GAME PROJECT
    CISP 400

    Author: Igor Shumskii
    Partner: N/A

    Description:
    This program uses the Chaos Game algorithm
    to generate a Sierpinski Triangle using SFML.
*/

// Include important C++ libraries
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace sf;
using namespace std;

int main()
{
    // Create a video mode object
    VideoMode vm(1920, 1080);

    // Create and open a window for the game
    RenderWindow window(vm, "Chaos Game!!", Style::Default);

    // Store the three vertices of the triangle
    vector<Vector2f> vertices;

    // Store the starting point and all generated points
    vector<Vector2f> points;

    // Initialize the random number generator
    srand(time(0));

    // Load the font
    Font font;
    if (!font.loadFromFile("DejaVuSans.ttf"))
    {
        cout << "Error loading font" << endl;
        return 1;
    }

    // Create the instructions text
    Text instructions;
    instructions.setFont(font);
    instructions.setCharacterSize(30);
    instructions.setFillColor(Color::White);
    instructions.setPosition(20, 20);
    instructions.setString("Click to select the first vertex");

    while (window.isOpen())
    {
        /*
        ****************************************
        Handle the player's input
        ****************************************
        */

        Event event;

        while (window.pollEvent(event))
        {
            // Close the game when the window is closed
            if (event.type == Event::Closed)
            {
                window.close();
            }

            // Handle mouse click events
            if (event.type == Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == Mouse::Left)
                {
                    cout << "The left button was pressed" << endl;
                    cout << "Mouse x: " << event.mouseButton.x << endl;
                    cout << "Mouse y: " << event.mouseButton.y << endl;

                    // Store the first three clicks as vertices
                    if (vertices.size() < 3)
                    {
                        vertices.push_back(Vector2f(
                            event.mouseButton.x,
                            event.mouseButton.y));
                    }

                    // Store the fourth click as the starting point
                    else if (points.size() == 0)
                    {
                        points.push_back(Vector2f(
                            event.mouseButton.x,
                            event.mouseButton.y));

                        cout << "Starting point saved!" << endl;
                    }
                }
            }
        }

        // Close the game when ESC is pressed
        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        // Stop the loop if the window has been closed
        if (!window.isOpen())
        {
            break;
        }

        // Reset the Chaos Game when R is pressed
        if (Keyboard::isKeyPressed(Keyboard::R))
        {
            vertices.clear();
            points.clear();
        }

        /*
        ****************************************
        Update
        ****************************************
        */

        // Update instructions based on the user's progress
        if (vertices.size() == 0)
        {
            instructions.setString(
                "Click to select the first vertex");
        }
        else if (vertices.size() == 1)
        {
            instructions.setString(
                "Click to select the second vertex");
        }
        else if (vertices.size() == 2)
        {
            instructions.setString(
                "Click to select the third vertex");
        }
        else if (points.size() == 0)
        {
            instructions.setString(
                "Click to select the starting point");
        }
        else if (points.size() < 20000)
        {
            instructions.setString(
                "Generating Sierpinski Triangle...");
        }
        else
        {
            instructions.setString(
                "Generation complete! Press R to restart or ESC to exit.");
        }

        // Start the algorithm after the fourth mouse click
        if (points.size() > 0)
        {
            // Generate up to 100 points per frame
            // Stop when the vector contains 20,000 points
            for (int i = 0; i < 100 && points.size() < 20000; i++)
            {
                // Randomly select one of the three vertices
                int randomVertex = rand() % 3;

                // Get the last point from the vector
                Vector2f lastPoint = points.back();

                // Calculate the midpoint between the last point
                float newX = (lastPoint.x + vertices[randomVertex].x) / 2;
                float newY = (lastPoint.y + vertices[randomVertex].y) / 2;

                // Store the newly generated point in the vector
                points.push_back(Vector2f(newX, newY));
            }
        }

        /*
        ****************************************
        Draw
        ****************************************
        */

        // Clear the window before drawing the next frame
        window.clear(Color::Black);

        // Draw the triangle vertices as blue squares
        for (size_t i = 0; i < vertices.size(); i++)
        {
            RectangleShape point(Vector2f(10, 10));
            point.setPosition(vertices[i]);
            point.setFillColor(Color::Blue);
            window.draw(point);
        }

        // Draw all generated points as small white squares
        for (size_t i = 0; i < points.size(); i++)
        {
            RectangleShape point(Vector2f(1, 1));
            point.setPosition(points[i]);
            point.setFillColor(Color::White);
            window.draw(point);
        }

        // Display the instructions text
        window.draw(instructions);

        // Display the completed frame
        window.display();
    }

    return 0;
}