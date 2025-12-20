#include "ComplexPlane.h"
#include <cmath>
#include <complex>
using namespace std;

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
    m_pixel_size = {pixelWidth, pixelHeight};
    m_aspectRatio = (float)pixelHeight / pixelWidth;
    m_plane_center = {0, 0};
    m_plane_size = {BASE_WIDTH, BASE_HEIGHT * m_aspectRatio};
    m_zoomCount = 0;
    m_State = State::CALCULATING;
    // Initialize to standard Mandelbrot mode by default
    m_type = FractalType::MANDELBROT;
    m_color_offset = 0; // Start animation at 0

    m_vArray.setPrimitiveType(Points);
    m_vArray.resize(pixelWidth * pixelHeight);
    
    // Resize the memory bank to hold results for every pixel
    m_iterations.resize(pixelWidth * pixelHeight);
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
    target.draw(m_vArray);
}
// Switches the mode when 'B' is pressed and resets state to recalculate
void ComplexPlane::toggleFractalMode()
{
    if (m_type == FractalType::MANDELBROT) m_type = FractalType::BURNING_SHIP;
    else m_type = FractalType::MANDELBROT;
    m_State = State::CALCULATING;
}

void ComplexPlane::updateRender()
{
    // 1. If we moved or zoomed, do the Heavy Math (Multithreaded)
    if (m_State == State::CALCULATING)
    {
        //Multithreading implementation
        // Step 1: Find out how many CPU cores are available (usually 4, 8, or 16)
        unsigned int numThreads = std::thread::hardware_concurrency();
        if (numThreads == 0) numThreads = 4;

        vector<std::thread> threads;
        // Step 2: Calculate how many rows of pixels each thread should handle
        int rowsPerThread = m_pixel_size.y / numThreads;

// Step 3: Launch the threads!
        for (unsigned int i = 0; i < numThreads; i++)
        {
            // Calculate the starting and ending Y coordinate for this specific thread
            int startY = i * rowsPerThread;
            int endY = (i == numThreads - 1) ? m_pixel_size.y : (i + 1) * rowsPerThread;
            // Create the thread and tell it to run 'updateRegion' on its specific slice
            threads.push_back(thread(&ComplexPlane::updateRegion, this, startY, endY));
        }

// Step 4: Wait for all threads to finish their math before moving on
        for (auto& t : threads) t.join();
        m_State = State::DISPLAYING;
    }

    ////  update the colors (Fast Animation)
    // Color Animation (Happens EVERY frame)
    //This creates the Psychedelic effect.
    // We increment the offset and update the colors instantly without re-doing the math.
    m_color_offset++; // Move the rainbow forward
    
    updateColors();
}

void ComplexPlane::updateRegion(int startY, int endY)
{
    // Loop through only the rows assigned to this thread
    for (int i = startY; i < endY; i++)
    {
        for (int j = 0; j < m_pixel_size.x; j++)
        {
            // Just do the math and save it to the bank. Don't set colors yet.
            int index = j + i * m_pixel_size.x;
            
            m_vArray[index].position = {(float)j, (float)i};
            Vector2f coord = mapPixelToCoords({j, i});
            
            complex<double> c(coord.x, coord.y);
            m_iterations[index] = countIterations(c); // Save to Memory Bank
        }
    }
}

void ComplexPlane::updateColors()
{
    for (int i = 0; i < m_vArray.getVertexCount(); i++)
    {
        // Read from the bank, add the offset, and set the color
        int iter = m_iterations[i];
        Uint8 r, g, b;
        
        // We add the offset to 'iter' to make the colors cycle
        iterationsToRGB(iter + m_color_offset, r, g, b);
        
        m_vArray[i].color = {r, g, b};
    }
}

size_t ComplexPlane::countIterations(complex<double> coord)
{
    complex<double> z = coord;
    size_t i = 0;

//Check which fractal algorithm to use
    if (m_type == FractalType::MANDELBROT)
    {
        //// Standard Mandelbrot Formula: z = z^2 + c
        while (norm(z) < 4.0 && i < MAX_ITER)
        {
            z = z * z + coord;
            i++;
        }
    }
    else // Burning Ship
    {
        // Burning Ship Formula
        // Logic: abs(Re(z)) and abs(Im(z)) before squaring
        z = {0, 0};
        while (norm(z) < 4.0 && i < MAX_ITER)
        {
            double re = abs(z.real());
            double im = abs(z.imag());
            // Apply the Burning Ship variation
            double newRe = re*re - im*im + coord.real();
            double newIm = 2*re*im + coord.imag();
            
            z = {newRe, newIm};
            i++;
        }
    }
    return i;
}

void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{
    
    
    // This wraps the number so it stays between 0 and 64
    //Modulo Arithmetic for Color Cycling
    // The '%' operator wraps the colors so they repeat in a loop
    int region = (count) % 50; 

    if (region < 10) { r=100 + region*10; g=0; b=0; }
    else if (region < 20) { r=255; g=(region-10)*20; b=0; }
    else if (region < 30) { r=255-(region-20)*20; g=255; b=0; }
    else if (region < 40) { r=0; g=255; b=(region-30)*20; }
    else { r=0; g=255-(region-40)*20; b=255; }
}

void ComplexPlane::zoomIn()
{
    m_zoomCount++;
    float zoomFactor = pow(BASE_ZOOM, m_zoomCount);
    float newX = BASE_WIDTH * zoomFactor;
    float newY = BASE_HEIGHT * m_aspectRatio * zoomFactor;
    m_plane_size = {newX, newY};
    m_State = State::CALCULATING;
}

void ComplexPlane::zoomOut()
{
    m_zoomCount--;
    float zoomFactor = pow(BASE_ZOOM, m_zoomCount);
    float newX = BASE_WIDTH * zoomFactor;
    float newY = BASE_HEIGHT * m_aspectRatio * zoomFactor;
    m_plane_size = {newX, newY};
    m_State = State::CALCULATING;
}

void ComplexPlane::setCenter(Vector2i mousePixel)
{
    Vector2f coord = mapPixelToCoords(mousePixel);
    m_plane_center = coord;
    m_State = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
    m_mouseLocation = mapPixelToCoords(mousePixel);
}

void ComplexPlane::loadText(Text& text)
{
    stringstream ss;

    // Line 1: Mode
    if (m_type == FractalType::MANDELBROT) ss << "Mode: Mandelbrot (Main Project)" << endl;
    else ss << "Mode: Burning Ship" << endl;
    
    // Line 2 & 3: Coordinates
    ss << "Center: (" << m_plane_center.x << ", " << m_plane_center.y << ")" << endl;
    ss << "Cursor: (" << m_mouseLocation.x << ", " << m_mouseLocation.y << ")" << endl;
    
    // Line 4: Instructions
    ss << "Left-Click: Zoom In | Right-Click: Zoom Out"<< endl;
    // EXTRA CREDIT: Added instructions for the 'B' key
    ss << "Press 'B': Switch Mode";

    text.setString(ss.str());
}

Vector2f ComplexPlane::mapPixelToCoords(const Vector2i& mousePixel) const
{
    float minX = m_plane_center.x - m_plane_size.x / 2.0f;
    float minY = m_plane_center.y - m_plane_size.y / 2.0f;
    float maxY = m_plane_center.y + m_plane_size.y / 2.0f;

    float offsetX = (float)mousePixel.x / m_pixel_size.x; 
    float real = minX + offsetX * m_plane_size.x;

    float offsetY = (float)mousePixel.y / m_pixel_size.y; 
    float imag = maxY - offsetY * m_plane_size.y; 

    return {real, imag};
}