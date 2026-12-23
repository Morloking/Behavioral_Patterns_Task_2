#pragma once
#include <memory>
#include <filesystem>
#include <string>
#include <vector>

namespace observe {
	enum class MessageTypes {
		kWarning = 1,
		kError,
		kFatalError
	};

	class Observer {
	public:
		Observer() = default;
		virtual ~Observer() = default;

		virtual void OnWarning(const std::string& message) {}
		virtual void OnError(const std::string& message) {}
		virtual void OnFatalError(const std::string& message) {}
	};
	class WarningObserver : public Observer {
	public:
		 void OnWarning(const std::string& message) override;
	};
	class ErrorObserver : public Observer {
	public:
		explicit ErrorObserver(std::filesystem::path filepath);
		void OnError(const std::string& message) override;
	private:
		std::filesystem::path filepath_;
	};
	class FatalErrorObserver : public Observer {
	public:
		explicit FatalErrorObserver(std::filesystem::path filepath);
		void OnFatalError(const std::string& message) override;
	private:
		std::filesystem::path filepath_;
	};

	///////
	class Observed {
	public:
		void Warning(const std::string& message) const;
		void Error(const std::string& message) const;
		void FatalError(const std::string& message) const;

		void AddObserver(std::weak_ptr<Observer> observer);
	private:
		void NotifyObservers(const std::string& message, MessageTypes msg_type) const;
	
		mutable std::vector<std::weak_ptr<Observer>> observers_;
	};
}