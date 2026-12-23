#include <iostream>
#include <memory>
#include <string>
#include <string_view>

#include "observer.h"

namespace test::msgs {
	inline constexpr std::string_view kWarningMsg = "Test warning";
	inline constexpr std::string_view kErrorMsg = "Test error";
	inline constexpr std::string_view kFatalErrorMsg = "Test fatal error";
}
namespace test::filepaths {
	inline constexpr std::string_view kLogFilepath = "log.txt";
}


int main() {
	auto warning_observer = std::make_shared<observe::WarningObserver>();
	auto error_observer = std::make_shared<observe::ErrorObserver>(test::filepaths::kLogFilepath);
	auto fatal_error_observer = std::make_shared<observe::FatalErrorObserver>(test::filepaths::kLogFilepath);

	std::weak_ptr<observe::WarningObserver> warning_observer_weak = warning_observer;
	std::weak_ptr<observe::ErrorObserver> error_observer_weak = error_observer;
	std::weak_ptr<observe::FatalErrorObserver> fatal_error_observer_weak = fatal_error_observer;
	

	auto observed_object = std::make_unique<observe::Observed>();
	observed_object->AddObserver(warning_observer_weak);
	observed_object->AddObserver(error_observer_weak);
	observed_object->AddObserver(fatal_error_observer_weak);

	observed_object->Warning(std::string(test::msgs::kWarningMsg));
	observed_object->Error(std::string(test::msgs::kErrorMsg));
	observed_object->FatalError(std::string(test::msgs::kFatalErrorMsg));

	return 0;
}