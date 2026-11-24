// SPDX-License-Identifier: Apache-2.0
#include "btaddr.h"

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/unique_fd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace {
constexpr char kRawdata[] = "/dev/block/platform/msm_sdcc.1/by-name/rawdata";
constexpr off64_t kRecordOffset = 0x36800;
constexpr char kAddressFile[] = "/dev/ef65-bluetooth/bdaddr";
constexpr char kTemporaryFile[] = "/dev/ef65-bluetooth/bdaddr.tmp";
}

int main() {
    android::base::unique_fd rawdata(open(kRawdata, O_RDONLY | O_CLOEXEC));
    if (rawdata < 0) {
        PLOG(ERROR) << "Cannot open EF65 factory rawdata";
        return 1;
    }

    uint8_t record[pantech::ef65::kFactoryRecordSize];
    if (!android::base::ReadFullyAtOffset(rawdata.get(), record, sizeof(record),
                                         kRecordOffset)) {
        LOG(ERROR) << "Cannot read complete EF65 factory Bluetooth record";
        return 1;
    }

    char address[pantech::ef65::kAddressSize];
    if (!pantech::ef65::DecodeFactoryAddress(record, sizeof(record), address)) {
        LOG(ERROR) << "Invalid EF65 factory Bluetooth record";
        return 1;
    }

    // Publish only a complete validated address, in RAM. Never repair EFS/NV.
    // init's restrictive umask must not hide this file from the Bluetooth HAL.
    umask(022);
    android::base::unique_fd output(open(kTemporaryFile,
            O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC | O_NOFOLLOW, 0444));
    if (output < 0) {
        PLOG(ERROR) << "Cannot create EF65 Bluetooth address file";
        return 1;
    }
    if (!android::base::WriteFully(output.get(), address, sizeof(address) - 1)) {
        PLOG(ERROR) << "Cannot write EF65 Bluetooth address file";
        unlink(kTemporaryFile);
        return 1;
    }
    if (rename(kTemporaryFile, kAddressFile) != 0) {
        PLOG(ERROR) << "Cannot publish EF65 Bluetooth address file";
        unlink(kTemporaryFile);
        return 1;
    }

    LOG(INFO) << "Loaded EF65 factory Bluetooth address from rawdata";
    return 0;
}
