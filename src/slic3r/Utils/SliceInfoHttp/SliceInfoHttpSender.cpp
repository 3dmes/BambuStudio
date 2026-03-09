#include "SliceInfoHttpSender.hpp"
#include "Http.hpp"
#include <boost/log/trivial.hpp>

namespace SlicerInfoHttp {

void SliceInfoHttpSender::send(const std::string& url, const SliceInfoPayload& payload,
                               SuccessCallback on_success, ErrorCallback on_error) {
    if (url.empty()) {
        if (on_error) on_error("URL is empty");
        return;
    }

    std::string body = payload.to_json();
    auto http = Slic3r::Http::post(url);
    http.header("Content-Type", "application/json")
        .set_post_body(body)
        .on_complete([on_success](std::string /*body*/, unsigned /*status*/) {
            if (on_success) on_success();
        })
        .on_error([on_error](std::string body, std::string error, unsigned status) {
            std::string msg = error.empty() ? ("HTTP " + std::to_string(status)) : error;
            if (!body.empty()) msg += ": " + body.substr(0, 200);
            BOOST_LOG_TRIVIAL(error) << "SliceInfoHttp: " << msg;
            if (on_error) on_error(msg);
        })
        .perform();
}

} // namespace SlicerInfoHttp
