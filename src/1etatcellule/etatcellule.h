#ifndef ETATCELLULE_H
#define ETATCELLULE_H

//abstrait pour polymorph
class EtatCellule
{
public:
    virtual ~EtatCellule() {}
    virtual bool estVivant() const = 0;
};

//etat vivant ou mort
class EtatVivant : public EtatCellule
{
public:
    bool estVivant() const override { return true; }
};

class EtatMort : public EtatCellule
{
public:
    bool estVivant() const override { return false; }
};

//2 etat partagés pour toutes les cellules 
inline const EtatVivant VIVANT{};
inline const EtatMort   MORT{};

#endif