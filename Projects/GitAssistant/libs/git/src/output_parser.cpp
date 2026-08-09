#include <git/output_parser.h>
#include <sstream>

namespace git
{
    domain::ChangeType classify(char indexChar, char workTreeChar)
    {
        if (indexChar == '?' && workTreeChar == '?')
            return domain::ChangeType::Untracked;
        if (indexChar == 'A' || workTreeChar == 'A')
            return domain::ChangeType::Added;
        if (indexChar == 'D' || workTreeChar == 'D')
            return domain::ChangeType::Deleted;
        if (indexChar == 'R' || workTreeChar == 'R')
            return domain::ChangeType::Renamed;
        if (indexChar == 'M' || workTreeChar == 'M')
            return domain::ChangeType::Modified;

        return domain::ChangeType::Unknown;    
    }

    void addToBucket(domain::RepositoryStatus& status,const domain::FileChange& change)
    {
        switch (change.type)
        {
            case domain::ChangeType::Added:
                status.added.push_back(change);
                break;
            
            case domain::ChangeType::Modified:
                status.modified.push_back(change);
                break;

            case domain::ChangeType::Deleted:
                status.deleted.push_back(change);
                break;
                
            case domain::ChangeType::Renamed:
                status.renamed.push_back(change);
                break;
            
            case domain::ChangeType::Untracked:
                status.untracked.push_back(change);
                break;

            case domain::ChangeType::Unknown:
                break;
        }
    }

    domain::RepositoryStatus OutputParser::parseStatus(const std::string& porcelainOutput)
    {
        domain::RepositoryStatus status;

        std::istringstream stream(porcelainOutput);
        std::string line;

        while (std::getline(stream,line))
        {
            if(line.size() < 4) continue;

            char indexChar = line[0];       // M A D R U
            char workTreeChar = line[1];

            std::string path = line.substr(3);  //skip "XY " first 3

            domain::FileChange change;
            change.path = path;
            change.type = classify(indexChar,workTreeChar);

            addToBucket(status,change);
        }

        return status;
    }

    domain::commit OutputParser::parseLog(const std::string& logOutput)
    {
        
    }
};
