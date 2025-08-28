#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include "json.hpp" // Ensure this header file is in your project

// Use nlohmann::json namespace for convenience
using json = nlohmann::json;

// Define a structure to hold a data point (x, y)
struct Point {
    long long x;
    long long y;
};

// Function to decode a base-N string to a decimal value
long long decodeValue(const std::string& valueStr, int base) {
    long long decimalValue = 0;
    long long power = 1;
    
    // Convert string to a long long value in base 10
    // This supports bases up to 36 (using digits 0-9 and a-z)
    for (int i = valueStr.length() - 1; i >= 0; --i) {
        int digit;
        char c = valueStr[i];
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'a' && c <= 'z') {
            digit = c - 'a' + 10;
        } else {
            // Invalid character
            return -1; 
        }
        
        decimalValue += static_cast<long long>(digit) * power;
        power *= base;
    }
    return decimalValue;
}

// Function to perform Lagrange interpolation and find P(0)
long long lagrangeInterpolation(const std::vector<Point>& points) {
    long double c = 0.0;
    const int k = points.size();

    // The Lagrange formula is P(x) = Σ [y_j * Π (x - x_i) / (x_j - x_i)]
    // To find the constant term c, we evaluate P(0)
    // c = P(0) = Σ [y_j * Π (-x_i) / (x_j - x_i)]
    for (int j = 0; j < k; ++j) {
        long double term = static_cast<long double>(points[j].y);
        for (int i = 0; i < k; ++i) {
            if (j != i) {
                term *= static_cast<long double>(-points[i].x) / (static_cast<long double>(points[j].x) - static_cast<long double>(points[i].x));
            }
        }
        c += term;
    }
    
    return static_cast<long long>(roundl(c));
}

int main() {
    // Specify the JSON file name
    const std::string filename = "poly.json"; 
    
    // Read the JSON file
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return 1;
    }

    json jsonData;
    file >> jsonData;

    // Get n (total number of roots) and k (required roots for calculation)
    const int n = jsonData["keys"]["n"];
    const int k = jsonData["keys"]["k"];

    std::vector<Point> points;
    for (int i = 1; i <= n; ++i) {
        std::string key = std::to_string(i);
        if (jsonData.contains(key)) {
            const int x = i;
            const std::string baseStr = jsonData[key]["base"];
            const std::string valueStr = jsonData[key]["value"];
            const int base = std::stoi(baseStr);
            const long long y = decodeValue(valueStr, base);
            
            if (y != -1) {
                points.push_back({static_cast<long long>(x), y});
            }
        }
    }

    // Select the first k valid points to use for interpolation
    std::vector<Point> selectedPoints;
    for (int i = 0; i < k && i < points.size(); ++i) {
        selectedPoints.push_back(points[i]);
    }
    
    // Check if we have enough points
    if (selectedPoints.size() < k) {
        std::cerr << "Error: Not enough valid points found to satisfy k=" << k << std::endl;
        return 1;
    }

    // Calculate the constant term 'c' (the secret)
    long long c = lagrangeInterpolation(selectedPoints);

    // Print the final result
    std::cout << "The secret (constant 'c') is: " << c << std::endl;

    return 0;
}