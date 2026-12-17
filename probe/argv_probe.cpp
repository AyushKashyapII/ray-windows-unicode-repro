// argv_probe: shows how a non-ASCII path survives the trip
//   Python subprocess -> main(argc, argv) -> CreateProcess{A,W}
// which is the same trip Ray's dashboard agent command takes:
//   Python -> raylet.exe --dashboard_agent_command=... -> Process::Spawnvpe.
//
// Usage: argv_probe.exe <path-to-an-exe>    (spawns <path> with "child")
//        argv_probe.exe child               (child mode: exit 0)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>

#include <cstdio>
#include <cstring>
#include <string>

static void DumpNarrow(const char *label, const char *s) {
  std::printf("  %-34s", label);
  for (const unsigned char *p = reinterpret_cast<const unsigned char *>(s); *p; ++p) {
    std::printf("%02X ", *p);
  }
  std::printf("\n");
}

static void DumpWide(const char *label, const wchar_t *s) {
  std::printf("  %-34s", label);
  for (const wchar_t *p = s; *p; ++p) {
    std::printf("%04X ", static_cast<unsigned>(*p));
  }
  std::printf("\n");
}

static std::wstring Utf8ToWide(const std::string &s) {
  int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), NULL, 0);
  std::wstring out(n, L'\0');
  MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &out[0], n);
  return out;
}

static void Report(const char *label, BOOL ok, PROCESS_INFORMATION &pi) {
  if (ok) {
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    std::printf("  %-34sOK (child exit %lu)\n", label, code);
  } else {
    std::printf("  %-34sFAILED, GetLastError=%lu\n", label, GetLastError());
  }
}

int main(int argc, char **argv) {
  if (argc >= 2 && std::strcmp(argv[1], "child") == 0) {
    // Report which exe actually ran: a lossy path can resolve to a different, existing file.
    wchar_t self[MAX_PATH];
    GetModuleFileNameW(NULL, self, MAX_PATH);
    DumpWide("    child ran from (UTF-16):", self);
    return 0;
  }
  if (argc < 2) {
    std::fprintf(stderr, "usage: argv_probe <path-to-exe>\n");
    return 2;
  }

  int wargc = 0;
  wchar_t **wargv = CommandLineToArgvW(GetCommandLineW(), &wargc);
  if (wargv == NULL || wargc < 2) {
    std::fprintf(stderr, "CommandLineToArgvW failed\n");
    return 2;
  }

  std::printf("  GetACP() = %u\n", GetACP());
  DumpNarrow("narrow argv[1] bytes (main):", argv[1]);
  DumpWide("wide argv[1] UTF-16 (GetCommandLineW):", wargv[1]);

  // A: what Ray does today. Narrow argv straight into CreateProcessA.
  {
    std::string cmd = "\"" + std::string(argv[1]) + "\" child";
    STARTUPINFOA si = {sizeof(si)};
    PROCESS_INFORMATION pi = {};
    BOOL ok = CreateProcessA(NULL, &cmd[0], NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    Report("A narrow argv -> CreateProcessA:", ok, pi);
  }
  // B: fix only the spawn site. Treat the narrow argv as UTF-8, widen, CreateProcessW.
  {
    std::wstring cmd = L"\"" + Utf8ToWide(argv[1]) + L"\" child";
    STARTUPINFOW si = {sizeof(si)};
    PROCESS_INFORMATION pi = {};
    BOOL ok = CreateProcessW(NULL, &cmd[0], NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    Report("B narrow argv as UTF-8 -> W:", ok, pi);
  }
  // C: fix the entry point too. Wide argv straight into CreateProcessW.
  {
    std::wstring cmd = L"\"" + std::wstring(wargv[1]) + L"\" child";
    STARTUPINFOW si = {sizeof(si)};
    PROCESS_INFORMATION pi = {};
    BOOL ok = CreateProcessW(NULL, &cmd[0], NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    Report("C wide argv -> CreateProcessW:", ok, pi);
  }

  LocalFree(wargv);
  return 0;
}
