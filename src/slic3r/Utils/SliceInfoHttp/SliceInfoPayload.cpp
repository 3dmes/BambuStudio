#include "SliceInfoPayload.hpp"
#include <sstream>
#include <iomanip>

namespace SlicerInfoHttp {

static std::string escape_json_string(const std::string& s) {
    std::ostringstream oss;
    for (char c : s) {
        switch (c) {
            case '"': oss << "\\\""; break;
            case '\\': oss << "\\\\"; break;
            case '\n': oss << "\\n"; break;
            case '\r': oss << "\\r"; break;
            case '\t': oss << "\\t"; break;
            default: oss << c; break;
        }
    }
    return oss.str();
}

static std::string filament_usage_to_json(const FilamentUsage& fu) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4);
    oss << "{\"model_volumes_mm3\":" << fu.model_volumes_mm3
        << ",\"support_volumes_mm3\":" << fu.support_volumes_mm3
        << ",\"wipe_tower_volumes_mm3\":" << fu.wipe_tower_volumes_mm3
        << ",\"flush_volumes_mm3\":" << fu.flush_volumes_mm3
        << ",\"total_volumes_mm3\":" << fu.total_volumes_mm3
        << ",\"model_used_g\":" << fu.model_used_g
        << ",\"support_used_g\":" << fu.support_used_g
        << ",\"flush_used_g\":" << fu.flush_used_g
        << ",\"wipe_tower_used_g\":" << fu.wipe_tower_used_g
        << ",\"total_used_g\":" << fu.total_used_g << "}";
    return oss.str();
}

std::string SliceInfoPayload::to_json() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4);
    oss << "{";
    oss << "\"print_time_seconds\":" << print_time_seconds << ",";
    oss << "\"prepare_time_seconds\":" << prepare_time_seconds << ",";
    oss << "\"filaments\":{";
    bool first = true;
    for (const auto& [k, fu] : filaments) {
        if (!first) oss << ",";
        oss << "\"" << k << "\":" << filament_usage_to_json(fu);
        first = false;
    }
    oss << "},";
    oss << "\"total_cost\":" << total_cost << ",";
    oss << "\"plate_index\":" << plate_index << ",";
    oss << "\"slicer_name\":\"" << escape_json_string(slicer_name) << "\",";
    oss << "\"bed_width_mm\":" << bed_width_mm << ",";
    oss << "\"bed_depth_mm\":" << bed_depth_mm << ",";
    oss << "\"bed_height_mm\":" << bed_height_mm << ",";
    oss << "\"part_min_x_mm\":" << part_min_x_mm << ",";
    oss << "\"part_min_y_mm\":" << part_min_y_mm << ",";
    oss << "\"part_min_z_mm\":" << part_min_z_mm << ",";
    oss << "\"part_max_x_mm\":" << part_max_x_mm << ",";
    oss << "\"part_max_y_mm\":" << part_max_y_mm << ",";
    oss << "\"part_max_z_mm\":" << part_max_z_mm << ",";
    oss << "\"part_width_mm\":" << part_width_mm << ",";
    oss << "\"part_depth_mm\":" << part_depth_mm << ",";
    oss << "\"part_height_mm\":" << part_height_mm;
    oss << "}";
    return oss.str();
}

} // namespace SlicerInfoHttp
