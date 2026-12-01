#include <fstream>
#include <string>
#include <variant>
#include <vector>

#include <gtest/gtest.h>

#include "OpticsParser.hpp"

namespace
{
    // Writes the content exactly as given. Line endings are not translated.
    std::string writtenFile(const std::string & fileName, const std::string & content)
    {
        std::ofstream out(fileName, std::ios::binary);
        out << content;
        return fileName;
    }

    size_t numberOfMeasurements(const OpticsParser::ProductData & product)
    {
        return std::get<std::vector<OpticsParser::WLData>>(product.measurements.value()).size();
    }
}   // namespace

// The Optics program writes its files with Windows line endings and with an empty line at the
// end. Read on Linux or macOS, the last line holds a carriage return and is not empty.
// Input:  two rows of measured data, Windows line endings, an empty line at the end
// Output: two measurements; the last line is not read as a row of measured data
TEST(OpticsFileBlankLines, WindowsLineEndingsWithAnEmptyLineAtTheEnd)
{
    const auto fileName{writtenFile("WindowsLineEndings.dat",
                                    "{ Units, Wavelength Units } SI Microns\r\n"
                                    "{ Thickness } 3.048\r\n"
                                    "{ Type: Monolithic }\r\n"
                                    "0.300    0.0020    0.0470    0.0480\r\n"
                                    "0.305    0.0030    0.0470    0.0480\r\n"
                                    "\r\n")};

    const auto product{OpticsParser::parseOpticsFile(fileName)};

    ASSERT_EQ(numberOfMeasurements(product), 2u);
    EXPECT_NEAR(product.thickness.value(), 3.048, 1e-12);
}

// Input:  a line of spaces and a tab between two rows of measured data
// Output: two measurements
TEST(OpticsFileBlankLines, LineOfSpacesIsSkipped)
{
    const auto fileName{writtenFile("LineOfSpaces.dat",
                                    "{ Units, Wavelength Units } SI Microns\n"
                                    "{ Thickness } 3.048\n"
                                    "{ Type: Monolithic }\n"
                                    "0.300    0.0020    0.0470    0.0480\n"
                                    "   \t \n"
                                    "0.305    0.0030    0.0470    0.0480\n")};

    const auto product{OpticsParser::parseOpticsFile(fileName)};

    EXPECT_EQ(numberOfMeasurements(product), 2u);
}
