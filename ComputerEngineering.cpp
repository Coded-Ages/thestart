/*
programme: computer engineering*/

#include <iostream>

class Colour {
private:
    int red;
    int green;
    int blue;
    float alpha;

    void capCheck() {
        if (red > 255) red = 255;
        if (green > 255) green = 255;
        if (blue > 255) blue = 255;
        if (alpha > 1.0f) alpha = 1.0f;
    }

public:
    // Creating default constructor
    Colour() : red(0), green(0), blue(0), alpha(1.0f) {}

    // Overloaded constructor with default alpha = 1.0
    Colour(int r, int g, int b, float a = 1.0f) : red(r), green(g), blue(b), alpha(a) {
        capCheck();
    }

    // Getters
    int getRed() const { return red; }
    int getGreen() const { return green; }
    int getBlue() const { return blue; }
    float getAlpha() const { return alpha; }

    // Setters
    void setRed(int r) { red = r; capCheck(); }
    void setGreen(int g) { green = g; capCheck(); }
    void setBlue(int b) { blue = b; capCheck(); }
    void setAlpha(float a) { alpha = a; capCheck(); }

    // Display function
    void showColour() const {
        std::cout << "Red: " << red
                  << ", Green: " << green
                  << ", Blue: " << blue
                  << ", Alpha: " << alpha << std::endl;
    }

    // Declaration of addColour function
    void addColour(const Colour& other);
};

// Definition of addColour outside the class
void Colour::addColour(const Colour& other) {
    red += other.red;
    green += other.green;
    blue += other.blue;
    alpha += other.alpha;
    capCheck();
}

// Function to mix n Colour objects from an array
Colour mixColours(const Colour colours[], int n) {
    Colour result;
    for (int i = 0; i < n; ++i) {
        result.addColour(colours[i]);
    }
    // capCheck is already called inside addColour, but call again to be safe
    return result;
}

int main() {
    // colour1 with default constructor
    Colour colour1;

    // b. Set all channels of colour1 to 255
    colour1.setRed(255);
    colour1.setGreen(255);
    colour1.setBlue(255);

    // purple with 4-argument constructor (default alpha)
    Colour purple(128, 0, 128);

    // purple5 as copy of purple, change alpha to 0.2
    Colour purple5 = purple;
    purple5.setAlpha(0.2f);

    //orange with 4-argument constructor with alpha 0.4
    Colour orange(255, 165, 0, 0.4f);

    // f. Add purple5 to orange using addColour, display orange
    orange.addColour(purple5);
    std::cout << "Orange after adding purple5: ";
    orange.showColour();

    //  pink, blue, green, yellow Colour objects
    Colour pink(255, 192, 203);
    Colour blue(0, 0, 255);
    Colour green(0, 255, 0);
    Colour yellow(255, 255, 0);

    //array
    Colour coloursArray[] = {pink, blue, green, yellow};

    // colours using mixColours, display the result
    Colour mixedColour = mixColours(coloursArray, 4);
    std::cout << "Mixed colour: ";
    mixedColour.showColour();

    return 0;
}
