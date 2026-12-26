#include "updates.h"

#include <utility>

namespace sparks {

namespace {

self_update::Options options(std::filesystem::path state_folder, const std::string &server) {
  self_update::Options wanted;
  wanted.product = "Sparks of Hope: Revamped";
  wanted.repository = "SomeoneIsWorking/sparks-of-hope-revamped";
  wanted.version = SPARKS_VERSION;
#ifdef _WIN32
  wanted.asset = "Sparks_of_Hope_Revamped-windows-x86_64.zip";
  wanted.program = "Sparks of Hope Revamped.exe";
#else
  wanted.asset = "Sparks_of_Hope_Revamped-x86_64.AppImage";
#endif
  wanted.keys = {SPARKS_UPDATE_KEYS};
  wanted.state_dir = std::move(state_folder);
#ifdef SPARKS_RELEASE_BUILD
  wanted.release_build = true;
#endif
  if (!server.empty()) {
    wanted.api = server;
  }
  return wanted;
}

/// The first sentence of a release's notes; the card has no room for more.
std::string summary(const std::string &notes) {
  const std::string line = notes.substr(0, notes.find('\n'));
  const std::size_t end = line.find(". ");
  return end == std::string::npos ? line : line.substr(0, end + 1);
}

} // namespace

Updates::Updates(std::filesystem::path state_folder, const std::string &server)
    : updater_(options(std::move(state_folder), server)) {}

void Updates::look_quietly() {
  updater_.check_quietly();
}

void Updates::advance() {
  const self_update::Status status = updater_.status();
  switch (status.step) {
  case self_update::Step::Idle:
  case self_update::Step::Current:
  case self_update::Step::Failed:
    updater_.check_now();
    break;
  case self_update::Step::Available:
    if (status.installable) {
      updater_.update();
    } else {
      updater_.check_now();
    }
    break;
  case self_update::Step::Ready:
    updater_.restart_when_closed();
    restart_ = true;
    break;
  default:
    break;
  }
}

std::string Updates::next_step() const {
  const self_update::Status status = updater_.status();
  switch (status.step) {
  case self_update::Step::Idle:
  case self_update::Step::Current:
  case self_update::Step::Failed:
    return "Check now";
  case self_update::Step::Available:
    return status.installable ? "Install" : "Check again";
  case self_update::Step::Ready:
    return "Restart";
  default:
    return "Please wait";
  }
}

std::string Updates::name() const {
  const self_update::Status status = updater_.status();
  switch (status.step) {
  case self_update::Step::Available:
    return status.newest + " is out";
  case self_update::Step::Ready:
    return "Restart";
  case self_update::Step::Checking:
    return "Looking";
  case self_update::Step::Downloading:
    return "Downloading";
  case self_update::Step::Preparing:
    return "Checking";
  default:
    return SPARKS_VERSION;
  }
}

std::string Updates::description() const {
  const self_update::Status status = updater_.status();
  switch (status.step) {
  case self_update::Step::Idle:
    return status.returned_from.empty() ? "Look for a newer version."
                                        : "Version " + status.returned_from + " did not start, so this one is back.";
  case self_update::Step::Current:
    return "This is the newest version.";
  case self_update::Step::Failed:
    return status.error;
  case self_update::Step::Available:
    return (status.installable ? "Can be installed now. " : status.not_installable + " ") + summary(status.notes);
  case self_update::Step::Ready:
    return "Restarting closes the game and starts " + status.newest + ". Save first.";
  case self_update::Step::Checking:
    return "Asking for the newest version.";
  case self_update::Step::Downloading:
    return "Version " + status.newest + " is being downloaded.";
  case self_update::Step::Preparing:
    return "Version " + status.newest + " is started once to see that it works.";
  }
  return {};
}

std::string_view port_version() {
  return SPARKS_VERSION;
}

std::optional<int> begin_updates(int count, char **arguments) {
  return self_update::startup(count, arguments, SPARKS_VERSION);
}

} // namespace sparks
