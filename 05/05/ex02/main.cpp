#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(NULL));

    std::cout << "\n========== DEFAULT CONSTRUCTORS ==========\n";

    ShrubberyCreationForm def_tree;
    RobotomyRequestForm def_robot;
    PresidentialPardonForm def_pardon;
    std::cout << def_tree << std::endl;
    std::cout << def_robot << std::endl;
    std::cout << def_pardon << std::endl;

    Bureaucrat boss("POPOK", 1);

    std::cout << "\n========== SHRUBBERY FORM ==========\n";

    ShrubberyCreationForm tree("home");
    Bureaucrat gardener("PNDUK", 146);
    Bureaucrat tree_exec("TREE_EXEC", 138);

    boss.executeForm(tree);
    gardener.signForm(tree);
    gardener.incrementGrade();
    gardener.signForm(tree);
    tree_exec.executeForm(tree);
    tree_exec.incrementGrade();
    tree_exec.executeForm(tree);
    std::cout << tree << std::endl;

    std::cout << "\n========== ROBOTOMY FORM ==========\n";

    RobotomyRequestForm robot("Bender");
    Bureaucrat doctor("DOCTOR", 73);
    Bureaucrat robot_exec("ROBOT_EXEC", 46);

    boss.executeForm(robot);
    doctor.signForm(robot);
    doctor.incrementGrade();
    doctor.signForm(robot);
    robot_exec.executeForm(robot);
    robot_exec.incrementGrade();
    for(int i = 0; i < 10; ++i)
        robot_exec.executeForm(robot);
    std::cout << robot << std::endl;

    std::cout << "\n========== PRESIDENTIAL PARDON FORM ==========\n";

    PresidentialPardonForm pardon("Arthur Dent");
    Bureaucrat signer("SIGNER", 26);
    Bureaucrat president("PRESIDENT", 6);

    boss.executeForm(pardon);
    signer.signForm(pardon);
    signer.incrementGrade();
    signer.signForm(pardon);
    president.executeForm(pardon);
    president.incrementGrade();
    president.executeForm(pardon);
    std::cout << pardon << std::endl;

    std::cout << "\n========== COPY CONSTRUCTORS ==========\n";

    ShrubberyCreationForm tree_copy(tree);
    RobotomyRequestForm robot_copy(robot);
    PresidentialPardonForm pardon_copy(pardon);
    boss.executeForm(tree_copy);
    boss.executeForm(robot_copy);
    boss.executeForm(pardon_copy);

    std::cout << "\n========== COPY ASSIGNMENT OPERATORS ==========\n";

    def_tree = tree;
    def_robot = robot;
    def_pardon = pardon;
    boss.executeForm(def_tree);
    boss.executeForm(def_robot);
    boss.executeForm(def_pardon);

    std::cout << "\n========== DIRECT EXECUTE EXCEPTION ==========\n";

    try
    {
        PresidentialPardonForm unsigned_form("Ford Prefect");
        unsigned_form.execute(boss);
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
