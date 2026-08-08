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

};
