// Copyright 2014 Dolphin Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include "Common/JitRegister.h"

#include <cstdio>
#include <cstdlib>
#include <string>

#include <fmt/format.h>

#include "Common/CommonTypes.h"
#include "Common/IOFile.h"

#if !defined(DOLPHIN_UWP)
#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif
#endif

#if defined USE_VTUNE
#include <jitprofiling.h>
#pragma comment(lib, "jitprofiling.lib")
#endif

#if !defined(DOLPHIN_UWP)
static File::IOFile s_perf_map_file;
#endif

namespace Common::JitRegister
{
static bool s_is_enabled = false;

void Init(const std::string& perf_dir)
{
  (void)perf_dir;
#ifdef USE_VTUNE
  s_is_enabled = true;
#endif

#if !defined(DOLPHIN_UWP)
  if (!perf_dir.empty() || getenv("PERF_BUILDID_DIR"))
  {
    const std::string dir = perf_dir.empty() ? "/tmp" : perf_dir;
    const std::string filename = fmt::format("{}/perf-{}.map", dir, getpid());
    if (s_perf_map_file.Open(filename, "w"))
    {
      // Disable buffering in order to avoid missing some mappings
      // in the event of a crash:
      std::setvbuf(s_perf_map_file.GetHandle(), nullptr, _IONBF, 0);
      s_is_enabled = true;
    }
  }
#endif
}

void Shutdown()
{
#ifdef USE_VTUNE
  iJIT_NotifyEvent(iJVM_EVENT_TYPE_SHUTDOWN, nullptr);
#endif

#if !defined(DOLPHIN_UWP)
  if (s_perf_map_file.IsOpen())
    s_perf_map_file.Close();
#endif

  s_is_enabled = false;
}

bool IsEnabled()
{
  return s_is_enabled;
}

void Register(const void* base_address, u32 code_size, const std::string& symbol_name)
{
  (void)base_address;
  (void)code_size;
  (void)symbol_name;
#ifdef USE_VTUNE
  iJIT_Method_Load jmethod = {0};
  jmethod.method_id = iJIT_GetNewMethodID();
  jmethod.method_load_address = const_cast<void*>(base_address);
  jmethod.method_size = code_size;
  jmethod.method_name = const_cast<char*>(symbol_name.c_str());
  iJIT_NotifyEvent(iJVM_EVENT_TYPE_METHOD_LOAD_FINISHED, (void*)&jmethod);
#endif

#if !defined(DOLPHIN_UWP)
  // Linux perf /tmp/perf-$pid.map:
  if (!s_perf_map_file)
    return;

  const auto entry = fmt::format("{} {:x} {}\n", fmt::ptr(base_address), code_size, symbol_name);
  s_perf_map_file.WriteBytes(entry.data(), entry.size());
#endif
}
}  // namespace Common::JitRegister
