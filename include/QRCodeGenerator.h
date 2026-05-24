#ifndef QRCODE_GENERATOR_H
#define QRCODE_GENERATOR_H

#include <string>

class QRCodeGenerator {
public:
    // Constructor
    QRCodeGenerator();

    // Generate QR code from student ID
    bool generateQRCode(const std::string& studentID, const std::string& outputFile);

    // Generate QR code with full student information
    bool generateQRCodeWithData(const std::string& data, const std::string& outputFile);

    // Create QR code in memory and return as string (for console output)
    std::string generateASCIIQRCode(const std::string& data);

    // Set QR code error correction level (L, M, Q, H)
    void setErrorCorrectionLevel(char level);

    // Set module size (pixel size)
    void setModuleSize(int size);

private:
    char errorCorrectionLevel;
    int moduleSize;

    // Helper method to encode data
    std::string encodeData(const std::string& data);
};

#endif // QRCODE_GENERATOR_H
