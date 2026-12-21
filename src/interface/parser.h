#include "matrix.h"
#include <string>

class MatrixParser {
private:
    float convertToFloat(const std::string& text) const;
    Complex parseComplex(const std::string& token) const;

public:
    Matrix parse(const std::string& input) const;
};
