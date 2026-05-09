#ifndef MICROVECTOREDITOR_CORE_SERIALIZATION_XML_ESCAPE_H_
#define MICROVECTOREDITOR_CORE_SERIALIZATION_XML_ESCAPE_H_

#include <string>
namespace microvectoreditor {
namespace serialization {

// Converts <, >, ', ", & appearing in the text to their corresponding XML
// entities
std::string EncodeEntities(const std::string& text);

// Converts "&lt;", "&gt;", "&apos;", "&quot;" and ""&amp;" entities appearing
// in the text to their decoded string versions
std::string DecodeEntities(const std::string& text);

}  // namespace serialization
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_CORE_SERIALIZATION_XML_ESCAPE_H_
