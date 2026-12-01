#ifndef ETATCELLULE_H
#define ETATCELLULE_H

//abstrait pour polymorph
class EtatCellule
{
public:
    virtual ~EtatCellule() {}
    virtual bool estVivant() const = 0;
};

//etats cellule definition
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

// clé état cellule 
inline const EtatVivant VIVANT{};
inline const EtatMort   MORT{};

#endif