#pragma once

#include "PCH.h"


class CreationClubContents
{
    private:
        CreationClubContents();
        ~CreationClubContents() = default;

        CreationClubContents(const CreationClubContents&) = delete;
        CreationClubContents(CreationClubContents&&) = delete;
        CreationClubContents& operator=(const CreationClubContents&) = delete;
        CreationClubContents& operator=(CreationClubContents&&) = delete;

    public:
        static CreationClubContents *GetInstance();
        bool IsCreationClubFile(const char* a_filename);

    public:
        std::vector<std::string>::iterator begin() noexcept;
        std::vector<std::string>::iterator end() noexcept;
        std::vector<std::string>::size_type size() const noexcept;
        std::vector<std::string>::reference operator[](std::vector<std::string>::size_type n) noexcept;
        std::vector<std::string>::reference at(std::vector<std::string>::size_type n) noexcept;

    private:
        std::vector<std::string> _cccVec;
};
