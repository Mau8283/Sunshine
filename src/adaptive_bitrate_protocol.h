/**
 * @file src/adaptive_bitrate_protocol.h
 * @brief Control-stream extension that lets a client change the video bitrate during a session.
 *
 * A host that can change the bitrate of its running encoder sets `feature_flag` in
 * `a=x-ss-general.featureFlags`. Only then does a client send `request_packet_type`.
 * Payload (little-endian): u16 version (1), u16 reserved, u32 bitrate in kbps, in the same
 * terms as the bitrate the client negotiated. The host never goes above the negotiated bitrate.
 */
#pragma once

// standard includes
#include <cstdint>
#include <cstring>
#include <optional>
#include <string_view>

namespace adaptive_bitrate_protocol {
  constexpr std::uint32_t feature_flag = 0x00020000;  ///< LI_FF_ADAPTIVE_BITRATE.
  constexpr std::uint16_t request_packet_type = 0x5613;  ///< Client to host: bitrate request.
  constexpr std::uint16_t version = 1;  ///< Payload version.
  constexpr std::size_t request_size = 8;  ///< Payload size.

  /**
   * @brief Parse a bitrate request.
   *
   * @param payload Control message payload, without the control header.
   * @return Requested bitrate in kbps, or empty when the payload is malformed.
   */
  inline std::optional<std::uint32_t> parse_request(std::string_view payload) {
    if (payload.size() < request_size) {
      return std::nullopt;
    }
    const auto *p = reinterpret_cast<const std::uint8_t *>(payload.data());
    const std::uint16_t v = static_cast<std::uint16_t>(p[0] | (p[1] << 8));
    const std::uint32_t kbps = static_cast<std::uint32_t>(p[4]) | (static_cast<std::uint32_t>(p[5]) << 8) |
                               (static_cast<std::uint32_t>(p[6]) << 16) | (static_cast<std::uint32_t>(p[7]) << 24);
    if (v != version || kbps == 0) {
      return std::nullopt;
    }
    return kbps;
  }
}  // namespace adaptive_bitrate_protocol
