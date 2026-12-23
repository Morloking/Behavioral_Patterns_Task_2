#include "logger.h"
#include "observer.h"

#include <filesystem>
#include <iostream>
#include <string>
namespace observe {
	void WarningObserver::OnWarning(const std::string& message) {
		logger::LogToConsole console_logger;
		logger::Print(console_logger, message);
	}
	ErrorObserver::ErrorObserver(std::filesystem::path filepath) : filepath_(filepath) {}
	void ErrorObserver::OnError(const std::string& message) {
		logger::LogToFile file_logger(filepath_);
		logger::Print(file_logger, message);
	}

	FatalErrorObserver::FatalErrorObserver(std::filesystem::path filepath) : filepath_(filepath) {}
	void FatalErrorObserver::OnFatalError(const std::string& message) {
		logger::LogToConsole console_logger;
		logger::LogToFile file_logger(filepath_);
		logger::Print(console_logger, message);
		logger::Print(file_logger, message);
	}
	///////
	void Observed::Warning(const std::string& message) const {
		NotifyObservers(message, MessageTypes::kWarning);
	}
	void Observed::Error(const std::string& message) const {
		NotifyObservers(message, MessageTypes::kError);
	}
	void Observed::FatalError(const std::string& message) const {
		NotifyObservers(message, MessageTypes::kFatalError);
	}
	void Observed::AddObserver(std::weak_ptr<Observer> observer) {
		if (!observer.expired()) { observers_.push_back(observer); }
	}

	void Observed::NotifyObservers(const std::string& message, MessageTypes msg_type) const {
		auto it = observers_.begin();
		while (it != observers_.end()) {
			auto locked_observer = it->lock();
			if (!locked_observer) { it = observers_.erase(it); continue; }
			switch (msg_type) {
			case MessageTypes::kWarning:
				locked_observer->OnWarning(message);
				break;
			case MessageTypes::kError:
				locked_observer->OnError(message);
				break;
			case MessageTypes::kFatalError:
				locked_observer->OnFatalError(message);
				break;
			default:
				break;
			}
			++it;
		}
	}
}