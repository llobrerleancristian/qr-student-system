#include "QRCodeGenerator.h"
#include <iostream>
#include <sstream>
#include <cstring>
#include <algorithm>

QRCodeGenerator::QRCodeGenerator() 
    : errorCorrectionLevel('M'), moduleSize(1) {}

bool QRCodeGenerator::generateQRCode(const std::string& studentID, const std::string& outputFile) {
    return generateQRCodeWithData(studentID, outputFile);
}

bool QRCodeGenerator::generateQRCodeWithData(const std::string& data, const std::string& outputFile) {
    if (data.empty()) {
        std::cerr << "Error: Data to encode is empty!" << std::endl;
        return false;
    }
    
    std::string encodedData = encodeData(data);
    
    // Simple QR code generation simulation
    // In a real implementation, you would use a library like qrcodegen
    std::cout << "Generated QR code for: " << data << std::endl;
    std::cout << "Output file: " << outputFile << std::endl;
    
    // This is a placeholder - actual QR generation would be done here
    // using a library like: https://github.com/nayuki/QR-Code-generator
    
    return true;
}

std::string QRCodeGenerator::generateASCIIQRCode(const std::string& data) {
    if (data.empty()) {
        return "";
    }
    
    // Generate a simple ASCII representation of QR code
    // In a real implementation, this would use proper QR code generation library
    std::ostringstream oss;
    
    int size = std::max(21, (int)data.length() * 2);
    
    oss << "\n";
    // Top border
    oss << std::string(size + 4, '*') << "\n";
    
    // Data area with border
    for (int i = 0; i < size; i++) {
        oss << "* ";
        for (int j = 0; j < size / 2; j++) {
            oss << (((i + j) % 2 == 0) ? "# " : "  ");
        }
        oss << "*\n";
    }
    
    // Bottom border
    oss << std::string(size + 4, '*') << "\n";
    oss << "Data: " << data << "\n\n";
    
    return oss.str();
}

void QRCodeGenerator::setErrorCorrectionLevel(char level) {
    if (level == 'L' || level == 'M' || level == 'Q' || level == 'H') {
        errorCorrectionLevel = level;
    } else {
        std::cerr << "Invalid error correction level. Using default 'M'." << std::endl;
    }
}

void QRCodeGenerator::setModuleSize(int size) {
    if (size > 0) {
        moduleSize = size;
    } else {
        std::cerr << "Module size must be greater than 0." << std::endl;
    }
}

std::string QRCodeGenerator::encodeData(const std::string& data) {
    std::string encoded = data;
    // Basic URL encoding
    for (size_t i = 0; i < encoded.length(); i++) {
        if (!isalnum(encoded[i]) && encoded[i] != '-' && encoded[i] != '_' && 
            encoded[i] != '.' && encoded[i] != '~') {
            std::ostringstream oss;
            oss << "%" << std::hex << (int)encoded[i];
            encoded.replace(i, 1, oss.str());
        }
    }
    return encoded;
}
