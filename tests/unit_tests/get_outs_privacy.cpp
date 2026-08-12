// Copyright (c) 2026, The Salvium Project
//
// All rights reserved.

#include <type_traits>
#include <utility>

#include "rpc/core_rpc_server_commands_defs.h"

namespace
{
  template<typename T, typename = void>
  struct has_wallet_output_key: std::false_type {};

  template<typename T>
  struct has_wallet_output_key<T, std::void_t<decltype(std::declval<T>().key)>>: std::true_type {};

  template<typename T, typename = void>
  struct has_key_provided_marker: std::false_type {};

  template<typename T>
  struct has_key_provided_marker<T, std::void_t<decltype(std::declval<T>().key_provided)>>: std::true_type {};

  static_assert(!has_wallet_output_key<cryptonote::get_outputs_out>::value,
      "/get_outs.bin requests must not let wallets identify a ring member by key");
  static_assert(!has_key_provided_marker<cryptonote::COMMAND_RPC_GET_OUTPUTS_BIN::outkey>::value,
      "/get_outs.bin responses must not acknowledge wallet-provided ring-member keys");
}
