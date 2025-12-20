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