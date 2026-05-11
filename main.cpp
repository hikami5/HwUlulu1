#include <iostream>
#include <fstream>
#include <string>

struct Fraction {
    int numerator;
    int denominator;
};

int main() {
    int size;
    std::cout << "Enter array size: ";
    std::cin >> size;

    Fraction* fractions = new Fraction[size];

    for (int i = 0; i < size; ++i) {
        std::cout << "Fraction [" << i << "]:" << std::endl;
        std::cout << "  Numerator: ";
        std::cin >> fractions[i].numerator;
        std::cout << "  Denominator: ";
        std::cin >> fractions[i].denominator;
    }

    std::string filename = "fractions.dat";
    std::ofstream outFile(filename, std::ios::binary);
    
    if (outFile.is_open()) {
        outFile.write(reinterpret_cast<char*>(fractions), sizeof(Fraction) * size);
        outFile.close();
        std::cout << "\nData saved to " << filename << std::endl;
    }

    delete[] fractions;
    fractions = nullptr;

    std::ifstream inFile(filename, std::ios::binary);
    if (inFile.is_open()) {
        Fraction* readFractions = new Fraction[size];
        
        inFile.read(reinterpret_cast<char*>(readFractions), sizeof(Fraction) * size);
        inFile.close();

        std::cout << "\nData from file:" << std::endl;
        for (int i = 0; i < size; ++i) {
            std::cout << readFractions[i].numerator << "/" << readFractions[i].denominator << std::endl;
        }

        delete[] readFractions;
    }

    return 0;
}
