#ifndef SLICEINFO_ADAPTER_HPP
#define SLICEINFO_ADAPTER_HPP

#include "SliceInfoHttp/SliceInfoPayload.hpp"

namespace Slic3r {
struct GCodeProcessorResult;
namespace GUI {
class PartPlate;
}
}

namespace Slic3r {
namespace GUI {

SlicerInfoHttp::SliceInfoPayload build_slice_info_payload(
    const GCodeProcessorResult* result,
    PartPlate* plate,
    double total_cost,
    const std::string& slicer_name);

} // namespace GUI
} // namespace Slic3r

#endif // SLICEINFO_ADAPTER_HPP
