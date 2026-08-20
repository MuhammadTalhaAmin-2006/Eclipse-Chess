#include "piece.h"
#include "board.h"
bool piece::isvertical(position s, position d) {
	return (s.ci == d.ci and s.ri != d.ri);

}
bool piece::ishorizontal(position s, position d) {
	return (s.ri == d.ri and s.ci != d.ci);

}
bool piece::isdiagnol(position s, position d) {
	int dr = s.ri - d.ri;
	int dc = s.ci - d.ci;
	return (abs(dr)) == (abs(dc));
}

bool piece::isverticalpathclear(position s, position d, Board* b) {
	if (s.ri < d.ri)
	{
		for (int i = s.ri + 1;i < d.ri;i++)
		{
			if (b->PieceAt(position{ i,s.ci }) != nullptr)
			{
				return false;
			}
		}
	}
	else
		for (int i = s.ri - 1;i > d.ri;i--)
		{
			if (b->PieceAt(position{ i,s.ci }) != nullptr)
			{
				return false;
			}
		}
	return true;
}
bool piece::ishorizontalpathclear(position s, position d, Board* b) {
	if (s.ci < d.ci)
	{
		for (int i = s.ci + 1; i < d.ci; i++)
		{
			if (b->PieceAt(position{ s.ri, i }) != nullptr)
			{
				return false;
			}
		}
	}
	else
	{
		for (int i = s.ci - 1; i > d.ci; i--)
		{
			if (b->PieceAt(position{ s.ri, i }) != nullptr)
			{
				return false;
			}
		}
	}
	return true;
}
bool piece::isdiagnolpathclear(position s, position d, Board* b) {
	int dr = d.ri - s.ri;
	int dc = d.ci - s.ci;

	if (dr > 0 and dc > 0)
	{
		for (int i = 1; i < dr; i++)
		{
			if (b->PieceAt(position{ s.ri + i, s.ci + i }) != nullptr)
			{
				return false;
			}
		}
	}
	else if (dr < 0 and dc > 0)
	{
		for (int i = 1; i < abs(dr); i++)
		{
			if (b->PieceAt(position{ s.ri - i, s.ci + i }) != nullptr)
			{
				return false;
			}
		}
	}
	else if (dr < 0 and dc < 0)
	{
		for (int i = 1; i < abs(dr); i++)
		{
			if (b->PieceAt(position{ s.ri - i, s.ci - i }) != nullptr)
			{
				return false;
			}
		}
	}
	else if (dr > 0 and dc < 0)
	{
		for (int i = 1; i < dr; i++)
		{
			if (b->PieceAt(position{ s.ri + i, s.ci - i }) != nullptr)
			{
				return false;
			}
		}
	}
	return true;
}
