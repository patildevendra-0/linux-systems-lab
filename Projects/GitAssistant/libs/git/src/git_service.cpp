#include<git/git_service.h>
#include<git/output_parser.h>

namespace git
{
    GitService::GitService(std::shared_ptr<IGitExecutor> executor):executor_(std::move(executor))
    {}

    domain::RepositoryStatus GitService::status()
    {
        auto result = executor_->status();
        return OutputParser::parseStatus(result.standardOutput);
    }

    bool GitService::commit(std::string& message)
    {
        auto result = executor_->commit(message);
        return result.succeeded();
    }

    bool GitService::fetch()
    {
        auto result = executor_->fetch();
        return result.succeeded();
    }

    bool GitService::pull()
    {
        auto result = executor_->pull();
        return result.succeeded();
    }

    bool GitService::push()
    {
        auto result = executor_->push();
        return result.succeeded();
    }

    bool GitService::stage(const std::vector<std::string> &paths)
    {
        return executor_->add(paths).succeeded();
    }

    bool GitService::unstage(const std::vector<std::string> &paths)
    {
        return executor_->reset(paths).succeeded();
    }

    

};