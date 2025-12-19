/*#include <SFML/Graphics.hpp>
#include "ComplexPlane.h"
#include <iostream>

//Created by Aqila Nasiry on 11/24/25.
using namespace sf;
using namespace std;

int main()
{
    // Here to get desktop resolution should divide by 2 for a  
      //windowed size
    unsigned int width = VideoMode::getDesktopMode().width / 2;
    unsigned int height = VideoMode::getDesktopMode().height / 2;

    RenderWindow window(VideoMode(width, height), "Mandelbrot Set", Style::Default);
    
    ComplexPlane plane(width, height);

    Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        cout << "Error: Could not load arial.ttf" << endl;
        return -1;
    }

    Text text;
    text.setFont(font);
    text.setCharacterSize(20);
    text.setFillColor(Color::White);
    text.setPosition(10, 10);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
            
            if (event.type == Event::MouseButtonPressed)
            {
                // Here nly register clicks inside the window
                Vector2i mousePos = Mouse::getPosition(window);
                if (mousePos.x >= 0 && mousePos.y >= 0 && 
                    mousePos.x < (int)width && mousePos.y < (int)height)
                {
                    plane.setCenter(mousePos);
                    
                    if (event.mouseButton.button == Mouse::Left)
                        plane.zoomIn();
                    else if (event.mouseButton.button == Mouse::Right)
                        plane.zoomOut();
                }




            }

            if (event.type == Event::MouseMoved)
            {
                plane.setMouseLocation(Mouse::getPosition(window));
            }
            
            if (Keyboard::isKeyPressed(Keyboard::Escape))
                window.close();
        }

        plane.updateRender();
        plane.loadText(text);

        window.clear();
        window.draw(plane);
        window.draw(text);
        window.display();
    }
    return 0;
}




*/





#include <SFML/Graphics.hpp>
#include <vector>
#include "ComplexPlane.h"

using namespace sf;
using namespace std;

int main()
{
    int pixelWidth = VideoMode::getDesktopMode().width / 2;
    int pixelHeight = VideoMode::getDesktopMode().height / 2;
    VideoMode vm(pixelWidth, pixelHeight);
    RenderWindow window(vm, "Mandelbrot Set", Style::Default);

    ComplexPlane plane(pixelWidth, pixelHeight);

    Font font;
    if (!font.loadFromFile("fonts/arial.ttf"))
    {
        // Handle error if needed
    }
    Text text;
    text.setFont(font);
    text.setCharacterSize(20);
    text.setFillColor(Color::White);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == Mouse::Right)
                {
                    plane.zoomOut();
                    plane.setCenter({event.mouseButton.x, event.mouseButton.y});
                }
                else if (event.mouseButton.button == Mouse::Left)
                {
                    plane.zoomIn();
                    plane.setCenter({event.mouseButton.x, event.mouseButton.y});
                }
            }

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Escape) window.close();
                if (event.key.code == Keyboard::B) plane.toggleFractalMode();
            }

            if (event.type == Event::MouseMoved)
            {
                plane.setMouseLocation({event.mouseMove.x, event.mouseMove.y});
            }
        }

        plane.updateRender();
        plane.loadText(text);

        window.clear();
        plane.draw(window, RenderStates::Default);
        window.draw(text);
        window.display();
    }
    return 0;
}