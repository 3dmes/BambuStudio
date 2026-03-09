#ifndef SLICERINFOHTTP_SLICEINFO_HTTP_SENDER_HPP
#define SLICERINFOHTTP_SLICEINFO_HTTP_SENDER_HPP

#include "SliceInfoPayload.hpp"
#include <functional>
#include <string>

namespace SlicerInfoHttp {

class SliceInfoHttpSender {
public:
    using SuccessCallback = std::function<void()>;
    using ErrorCallback = std::function<void(std::string error)>;

    void send(const std::string& url, const SliceInfoPayload& payload,
              SuccessCallback on_success, ErrorCallback on_error);
};

} // namespace SlicerInfoHttp

#endif // SLICERINFOHTTP_SLICEINFO_HTTP_SENDER_HPP
