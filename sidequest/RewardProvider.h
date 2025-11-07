#pragma once
using namespace std;

#include <map>

struct RewardTask
{
	int          nId;        //控件索引
	int          nType;      //任务类型
	int          focus;		 
	int          maxLevel;   //奖励级别
	std::wstring normal_ico; 
	std::wstring hot_ico;
	std::wstring sName;
	std::wstring sDesc; 
};

typedef std::function<void(int nType, int isFocus,int pos_x,int pos_y, int w, int h, std::wstring& sDesc)> OnItemClick;

class RewardProvider : public VirtualTileInterface
{
public:
	RewardProvider();
	~RewardProvider();

	virtual ui::Control* CreateElement() override;

	/**
	* @brief 填充指定子项
	* @param[in] control 子项控件指针
	* @param[in] index 索引
	* @return 返回创建后的子项指针
	*/
	virtual void FillElement(ui::Control *control, int index) override;

	/**
	* @brief 获取子项总数
	* @return 返回子项总数
	*/
	virtual int GetElementtCount() override;

public:
	void SetTotal(int nTotal);
	void SetData(int nTotal, vector<RewardTask> rtask);
	void RemoveTask(int nIndex);
	void ChangeTaskName(int nIndex, const std::wstring& sName);
	void UpdateReward(int nIndex, int focus, const std::wstring& sDesc);
	void UpdateIcon(int nIndex, int focusIcon);
	void ChangeTaskFocusInfo(int nIndex,int level, int focus, const std::wstring& sDesc);
	
	void OnClicked(int nType,int x, int y, int w, int h);
	void SetOnItemClick(OnItemClick itemClick);
private:
	int m_nTotal;
	std::vector<RewardTask> m_vTasks;
	nbase::NLock  lock_;

	OnItemClick m_OnItemClick;

};

