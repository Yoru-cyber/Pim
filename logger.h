#include "iostream"
#include "fstream"
constexpr auto LOG_FILE = "application.log";
class Logger {
private:
	static inline std::unique_ptr<std::ofstream> logFile;
	static bool initialized;
	Logger() = default;
	static void ensureInitialized() {
		if (!logFile) {
			logFile = std::make_unique<std::ofstream>("application.log", std::ios::app);
			if (!logFile->is_open()) {
				std::cerr << "Failed to open log file!" << std::endl;
				logFile.reset();  // Clear the failed stream
			}
		}
	}
public:
	// Note for me, this explicitly prevents copy construction.
	// Logger logger2 = logger1;  // COMPILE ERROR!
	// Logger logger3(logger1);   // COMPILE ERROR!
	Logger(const Logger&) = delete;
	//This explicitly prevents copy assignment.
	//Logger logger1;
	//Logger logger2;
	// logger2 = logger1;  // COMPILE ERROR
	Logger& operator=(const Logger&) = delete;
	static void log(const std::string& message) {
		ensureInitialized();
		if (logFile && logFile->is_open()) {
			*logFile << message << std::endl;
			logFile->flush();
		}
	}
	static void shutdown() {
		if (logFile->is_open()) {
			log("Logger shutting down");
			logFile->close();
		}
		initialized = false;
	}
};
