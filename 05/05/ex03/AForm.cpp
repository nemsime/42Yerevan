#include "AForm.hpp"
#include "Bureaucrat.hpp"

const std::string& AForm::getName() const
{
    return _name;
}

int AForm::get_Sgrade() const
{
    return s_grade;
}

int AForm::get_Egrade() const
{
    return e_grade;
}

bool AForm::getIsSigned() const
{
    return is_signed;
}

AForm::AForm(): _name("FORTYTWO_FORM"), is_signed(false), s_grade(42), e_grade(21){}

AForm::AForm(const AForm &other) : _name(other._name),is_signed(other.is_signed),s_grade(other.s_grade),e_grade(other.e_grade){}

AForm& AForm::operator=(const AForm& other)
{
    if(this != &other)
        is_signed = other.is_signed;
    return *this;
}

AForm::~AForm(){}

AForm::AForm(const std::string& name, int s_grade, int e_grade) : _name(name),is_signed(false),s_grade(s_grade),e_grade(e_grade)
{
    if (s_grade < 1 || e_grade < 1)
        throw GradeTooHighException();
    else if (s_grade > 150 || e_grade > 150)
        throw GradeTooLowException();
}

void AForm::beSigned(const Bureaucrat& bureaucrat)
{
    if(bureaucrat.getGrade() > s_grade)
        throw GradeTooLowException();
    is_signed = true;
}

void AForm::execute(Bureaucrat const &executor) const
{
    if(!is_signed)
        throw FormNotSignedException();
    if(executor.getGrade() > e_grade)
        throw GradeTooLowException();
    action();
}

const char *AForm::FormNotSignedException::what() const throw()
{
    return "Form is not signed!";
}

const char *AForm::GradeTooHighException::what() const throw()
{
    return "Grade is too high!";
}

const char *AForm::GradeTooLowException::what() const throw()
{
    return "Grade is too low!";
}

std::ostream& operator<<(std::ostream& out, const AForm& form)
{
    out << form.getName() << ", form sign grade is " << form.get_Sgrade() << ", execute grade is " << form.get_Egrade() << " is it signed?: " << form.getIsSigned();
    return out;
}
