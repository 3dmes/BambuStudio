#include "SliceInfoAdapter.hpp"
#include "PartPlate.hpp"
#include "libslic3r/GCode/GCodeProcessor.hpp"

namespace Slic3r {
namespace GUI {

SlicerInfoHttp::SliceInfoPayload build_slice_info_payload(
    const GCodeProcessorResult* result,
    PartPlate* plate,
    double total_cost,
    const std::string& slicer_name)
{
    SlicerInfoHttp::SliceInfoPayload payload;
    if (!result || !plate) return payload;

    const auto& ps = result->print_statistics;
    const size_t normal_mode = static_cast<size_t>(PrintEstimatedStatistics::ETimeMode::Normal);

    payload.print_time_seconds = ps.modes[normal_mode].time;
    payload.prepare_time_seconds = ps.modes[normal_mode].prepare_time;
    for (const auto& [filament_id, volume] : ps.total_volumes_per_extruder) {
        float density = (filament_id < result->filament_densities.size())
            ? result->filament_densities[filament_id]
            : 1.24f;  // Fallback PLA
        const double factor = density * 0.001;
        SlicerInfoHttp::FilamentUsage fu;
        fu.total_volumes_mm3 = volume;
        fu.total_used_g = volume * factor;
        auto it_model = ps.model_volumes_per_extruder.find(filament_id);
        if (it_model != ps.model_volumes_per_extruder.end()) {
            fu.model_volumes_mm3 = it_model->second;
            fu.model_used_g = it_model->second * factor;
        }
        auto it_support = ps.support_volumes_per_extruder.find(filament_id);
        if (it_support != ps.support_volumes_per_extruder.end()) {
            fu.support_volumes_mm3 = it_support->second;
            fu.support_used_g = it_support->second * factor;
        }
        auto it_flush = ps.flush_per_filament.find(filament_id);
        if (it_flush != ps.flush_per_filament.end()) {
            fu.flush_volumes_mm3 = it_flush->second;
            fu.flush_used_g = it_flush->second * factor;
        }
        auto it_wt = ps.wipe_tower_volumes_per_extruder.find(filament_id);
        if (it_wt != ps.wipe_tower_volumes_per_extruder.end()) {
            fu.wipe_tower_volumes_mm3 = it_wt->second;
            fu.wipe_tower_used_g = it_wt->second * factor;
        }
        payload.filaments[filament_id] = fu;
    }
    payload.total_cost = total_cost;
    payload.plate_index = plate->get_index();
    payload.slicer_name = slicer_name;

    // Druckplatte
    Vec2d size = plate->get_size();
    payload.bed_width_mm = size.x();
    payload.bed_depth_mm = size.y();
    const BoundingBoxf3& plate_bb = plate->get_bounding_box(false);
    payload.bed_height_mm = plate_bb.max(2) - plate_bb.min(2);
    if (payload.bed_height_mm <= 0) payload.bed_height_mm = 250.; // fallback

    // Bauteil
    BoundingBoxf3 part_bb = plate->get_objects_bounding_box();
    if (!part_bb.defined) {
        payload.part_min_x_mm = payload.part_min_y_mm = payload.part_min_z_mm = 0.;
        payload.part_max_x_mm = payload.part_max_y_mm = payload.part_max_z_mm = 0.;
        payload.part_width_mm = payload.part_depth_mm = payload.part_height_mm = 0.;
    } else {
        payload.part_min_x_mm = part_bb.min(0);
        payload.part_min_y_mm = part_bb.min(1);
        payload.part_min_z_mm = part_bb.min(2);
        payload.part_max_x_mm = part_bb.max(0);
        payload.part_max_y_mm = part_bb.max(1);
        payload.part_max_z_mm = part_bb.max(2);
        payload.part_width_mm = part_bb.max(0) - part_bb.min(0);
        payload.part_depth_mm = part_bb.max(1) - part_bb.min(1);
        payload.part_height_mm = part_bb.max(2) - part_bb.min(2);
    }

    return payload;
}

} // namespace GUI
} // namespace Slic3r
