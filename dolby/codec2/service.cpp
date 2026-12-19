// SPDX-License-Identifier: Apache-2.0

#include <C2Component.h>
#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <codec2/aidl/ComponentStore.h>
#include <minijail.h>

#include <csignal>
#include <memory>
#include <string>

// Exported by the Motorola Dolby Codec2 store. Use the AOSP ComponentStore
// wrapper rather than the stock dual AIDL/HIDL service executable.
namespace android {
std::shared_ptr<C2ComponentStore> GetCodec2DolbyComponentStore();
}  // namespace android

int main() {
    using ::aidl::android::hardware::media::c2::IComponentStore;
    using ::aidl::android::hardware::media::c2::utils::ComponentStore;

    // The device already ships these vendor Codec2 syscall policies.
    // Install the filter before creating any Binder threads.
    constexpr char kBaseSeccompPolicy[] =
            "/vendor/etc/seccomp_policy/codec2.vendor.base-arm64.policy";
    constexpr char kExtSeccompPolicy[] =
            "/vendor/etc/seccomp_policy/codec2.vendor.ext-arm64.policy";
    std::signal(SIGPIPE, SIG_IGN);
    ::android::SetUpMinijail(kBaseSeccompPolicy, kExtSeccompPolicy);

    constexpr uint32_t kThreadCount = 8;
    ABinderProcess_setThreadPoolMaxThreadCount(kThreadCount);
    ABinderProcess_startThreadPool();

    auto dolbyStore = ::android::GetCodec2DolbyComponentStore();
    if (!dolbyStore) {
        LOG(ERROR) << "Failed to obtain Dolby Codec2 component store";
        return 1;
    }

    auto store = ::ndk::SharedRefBase::make<ComponentStore>(dolbyStore);
    if (!store || store->status() != C2_OK) {
        LOG(ERROR) << "Failed to initialize Dolby Codec2 AIDL component store";
        return 1;
    }

    const std::string instance =
            std::string(IComponentStore::descriptor) + "/default9";
    const binder_exception_t status =
            AServiceManager_addService(store->asBinder().get(), instance.c_str());
    if (status != EX_NONE) {
        LOG(ERROR) << "Failed to register " << instance << ": " << status;
        return 1;
    }

    LOG(INFO) << "Registered Dolby Codec2 service: " << instance;
    ABinderProcess_joinThreadPool();
    return 1;
}
