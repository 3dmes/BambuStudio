#ifndef SLICERINFOHTTP_SLICEINFO_PAYLOAD_HPP
#define SLICERINFOHTTP_SLICEINFO_PAYLOAD_HPP

#include <map>
#include <string>
#include <cstddef>

namespace SlicerInfoHttp {

struct FilamentUsage {
    double model_volumes_mm3 = 0.;
    double support_volumes_mm3 = 0.;
    double wipe_tower_volumes_mm3 = 0.;
    double flush_volumes_mm3 = 0.;
    double total_volumes_mm3 = 0.;
    double model_used_g = 0.;
    double support_used_g = 0.;
    double flush_used_g = 0.;
    double wipe_tower_used_g = 0.;
    double total_used_g = 0.;
};

struct SliceInfoPayload {
    float print_time_seconds = 0.f;
    float prepare_time_seconds = 0.f;
    std::map<size_t, FilamentUsage> filaments;  // Gruppiert nach Extruder-Index
    double total_cost = 0.;
    int plate_index = 0;
    std::string slicer_name;

    // Druckplatte
    double bed_width_mm = 0.;
    double bed_depth_mm = 0.;
    double bed_height_mm = 0.;

    // Bauteil (BoundingBox)
    double part_min_x_mm = 0., part_min_y_mm = 0., part_min_z_mm = 0.;
    double part_max_x_mm = 0., part_max_y_mm = 0., part_max_z_mm = 0.;
    double part_width_mm = 0., part_depth_mm = 0., part_height_mm = 0.;

    std::string to_json() const;
};

} // namespace SlicerInfoHttp

#endif // SLICERINFOHTTP_SLICEINFO_PAYLOAD_HPP
