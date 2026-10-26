#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(NULL));

    std::cout << "\n========== INTERN CONSTRUCTORS ==========\n";

    Intern def;
    Intern copy(def);
    Intern copy_ass;
    copy_ass = copy;

    Bureaucrat boss("POPOK", 1);
    Bureaucrat low("PNDUK", 150);
    std::string names[3] = {"shrubbery creation", "robotomy request", "presidential pardon"};
    std::string targets[3] = {"garden", "Bender", "Arthur Dent"};

    for(int i = 0; i < 3; ++i)
    {
        std::cout << "\n========== " << names[i] << " ==========\n";

        AForm* form = NULL;
        try
        {
            form = copy_ass.makeForm(names[i], targets[i]);
            if(form)
            {
                std::cout << *form << std::endl;
                boss.executeForm(*form);
                low.signForm(*form);
                boss.signForm(*form);
                low.executeForm(*form);
                boss.executeForm(*form);
            }
        }
        catch (const std::exception& e)
        {
            std::cout << e.what() << std::endl;
        }
        delete form;
    }

    std::cout << "\n========== UNKNOWN FORM ==========\n";

    AForm* unknown = def.makeForm("coffee request", "POPOK");
    if(!unknown)
        std::cout << "No form was created." << std::endl;
    delete unknown;

    return 0;
}
