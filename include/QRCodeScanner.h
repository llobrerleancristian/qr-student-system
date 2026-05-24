#ifndef QRCODE_SCANNER_H
#define QRCODE_SCANNER_H

#include <string>
#include <vector>

class QRCodeScanner {
public:
    // Constructor
    QRCodeScanner();

    // Scan QR code from image file
    std::string scanQRCode(const std::string& imagePath);

    // Scan QR code from camera (if OpenCV is available)
    std::string scanQRCodeFromCamera();

    // Decode QR code data
    std::string decodeQRCode(const std::string& qrData);

    // Verify QR code validity
    bool verifyQRCode(const std::string& qrData);

    // Get last error message
    std::string getLastError() const;

private:
    std::string lastError;

    // Helper method to parse QR data
    std::vector<std::string> parseQRData(const std::string& data);
};

#endif // QRCODE_SCANNER_H
