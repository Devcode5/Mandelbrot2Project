
#ifndef COMPLEXPLANE_H
#define COMPLEXPLANE_H

#include <SFML/Graphics.hpp>
#include <complex>
#include <iostream>
#include <sstream>
// I included the thread library to allow parallel processing
#include <thread>
#include <vector>

using namespace sf;
using namespace std;

const unsigned int MAX_ITER = 64;
const float BASE_WIDTH = 4.0;
const float BASE_HEIGHT = 4.0;
const float BASE_ZOOM = 0.5;

enum class State { CALCULATING, DISPLAYING };
// Added this Enum to track which Fractal mode we are currently showing
enum class FractalType { MANDELBROT, BURNING_SHIP };

class ComplexPlane : public Drawable
{
public:
    ComplexPlane(int pixelWidth, int pixelHeight);
    void draw(RenderTarget& target, RenderStates states) const override;
    void updateRender();
    void zoomIn();
    void zoomOut();
    void setCenter(Vector2i mousePixel);
    void setMouseLocation(Vector2i mousePixel);
    void loadText(Text& text);
    // Function to switch between Mandelbrot and Burning Ship
    void toggleFractalMode();

private:
    size_t countIterations(complex<double> coord);
    void iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b);
    Vector2f mapPixelToCoords(const Vector2i& mousePixel) const;
    // I changed this to take a start/end Y range so threads can work on strips
    void updateRegion(int startY, int endY);
    void updateColors(); //  Updates colors without doing math

    VertexArray m_vArray;
    State m_State;
    Vector2f m_mouseLocation;
    Vector2i m_pixel_size;
    Vector2f m_plane_center;
    Vector2f m_plane_size;
    int m_zoomCount;
    float m_aspectRatio;

    FractalType m_type;
    //Variable to store the current fractal type
    // new vars
    std::vector<int> m_iterations; // for memory
    size_t m_color_offset;         // the animation timer
};

#endif