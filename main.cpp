#include <iostream>
#include <cmath>

int main() {
    int width = 40, height = 20;
    float angle = 0.5f; // Rotation in radians

    // Original triangle corners in [-5, 5] space
    float ax =  0, ay =  3;
    float bx =  3, by = -2;
    float cx = -3, cy = -2;

    // 1. Rotate corners
    float rax = ax * cos(angle) - ay * sin(angle);
    float ray = ax * sin(angle) + ay * cos(angle);
    float rbx = bx * cos(angle) - by * sin(angle);
    float rby = bx * sin(angle) + by * cos(angle);
    float rcx = cx * cos(angle) - cy * sin(angle);
    float rcy = cx * sin(angle) + cy * cos(angle);

    // 2. Draw grid
    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            // Convert canvas (col, row) to [-5, 5]
            float x = ((2.0f * col) / width - 1.0f) * 5.0f;
            float y = (1.0f - (2.0f * row) / height) * 5.0f;

            // Check which side of each edge (x, y) is on
            float e1 = (x - rax) * (rby - ray) - (y - ray) * (rbx - rax);
            float e2 = (x - rbx) * (rcy - rby) - (y - rby) * (rcx - rbx);
            float e3 = (x - rcx) * (ray - rcy) - (y - rcy) * (rax - rcx);

            // Inside triangle if all 3 checks share the same sign
            if ((e1 >= 0 && e2 >= 0 && e3 >= 0) || (e1 <= 0 && e2 <= 0 && e3 <= 0)) {
                if (fabs(e1) < 1.978f || fabs(e2) < 1.978f || fabs(e3) < 1.978f) {
                    std::cout << "\033[32m*\033[0m";   // Cyan '*' outline
                } else {
                    std::cout << "\033[36m#\033[0m"; // Italic green '#' fill
                }
            } else {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }
    return 0;
}
