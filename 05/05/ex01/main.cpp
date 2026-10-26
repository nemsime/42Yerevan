#include "Bureaucrat.hpp"
#include "Form.hpp"

int main()
{
    std::cout << "\n========== DEFAULT CONSTRUCTOR ==========\n";

    Bureaucrat def;
    std::cout << def << std::endl;

    std::cout << "\n========== COPY CONSTRUCTOR ==========\n";

    Bureaucrat copy(def);
    std::cout << copy << std::endl;

    std::cout << "\n========== COPY ASSIGNMENT OPERATOR ==========\n";

    Bureaucrat copy_ass;
    copy_ass = copy;
    std::cout << copy_ass << std::endl;

    std::cout << "\n========== VALID INCREMENT ==========\n";

    Bureaucrat a("POPOK", 2);
    std::cout << a << std::endl;

    a.incrementGrade();
    std::cout << a << std::endl;

    std::cout << "\n========== VALID DECREMENT ==========\n";

    Bureaucrat b("PNDUK", 149);
    std::cout << b << std::endl;

    b.decrementGrade();
    std::cout << b << std::endl;

    std::cout << "\n========== TOO HIGH GRADE INCREMENT ==========\n";

    try
    {
        a.incrementGrade();
        std::cout << a << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n========== TOO LOW GRADE DECREMENT ==========\n";

    try
    {
        b.decrementGrade();
        std::cout << b << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n========== INVALID CONSTRUCTORS ==========\n";

    try
    {
        Bureaucrat c("tooHigh", 0);
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    try
    {
        Bureaucrat d("tooLow", 151);
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n========== DEFAULT FORM ==========\n";

    Form form;
    std::cout << form << std::endl;

    std::cout << "\n========== GRADE TOO LOW TO SIGN ==========\n";

    Bureaucrat low("PNDUK", 43);
    low.signForm(form);
    std::cout << form << std::endl;

    std::cout << "\n========== SIGN AT REQUIRED GRADE ==========\n";

    def.signForm(form);
    std::cout << form << std::endl;
    def.signForm(form);

    std::cout << "\n========== FORM COPY CONSTRUCTOR ==========\n";

    Form form_copy(form);
    std::cout << form_copy << std::endl;

    std::cout << "\n========== FORM COPY ASSIGNMENT OPERATOR ==========\n";

    Form form_ass("OTHER_FORM", 100, 50);
    form_ass = form;
    std::cout << form_ass << std::endl;

    std::cout << "\n========== DIRECT SIGN EXCEPTION ==========\n";

    try
    {
        Form hard("HARD_FORM", 1, 1);
        hard.beSigned(low);
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n========== INVALID FORM GRADES ==========\n";

    int sign_grades[4] = {0, 151, 42, 42};
    int exec_grades[4] = {21, 21, 0, 151};
    for(int i = 0; i < 4; ++i)
    {
        try
        {
            Form invalid("INVALID_FORM", sign_grades[i], exec_grades[i]);
        }
        catch (const std::exception& e)
        {
            std::cout << e.what() << std::endl;
        }
    }

    std::cout << "\n========== FORM GRADE LIMITS ==========\n";

    Form highest("HIGHEST_FORM", 1, 1);
    Form lowest("LOWEST_FORM", 150, 150);
    a.signForm(highest);
    b.signForm(lowest);
    std::cout << highest << std::endl;
    std::cout << lowest << std::endl;

    return 0;
}
