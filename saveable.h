#ifndef SAVEABLE_H
#define SAVEABLE_H

// Interface (pure abstract class).
// Any class that can write itself to disk must implement save_to_file().
// image inherits this so it satisfies the "Saveable" contract in the UML.
class saveable {
public:
    virtual ~saveable() {}
    virtual void save_to_file(const char* path) = 0; // pure virtual
};

#endif
