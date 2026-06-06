class Logger
{
private:
    Logger() {}

public:
    static Logger &getInstance()
    {
        static Logger instance;
        return instance;
    }
};