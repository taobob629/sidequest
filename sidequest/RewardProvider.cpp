#include "stdafx.h"



int g_index = 1;

RewardProvider::RewardProvider()
	:m_nTotal(0)
{

}


RewardProvider::~RewardProvider()
= default;

ui::Control* RewardProvider::CreateElement()
{
	RewardItem* item = new RewardItem;
	ui::GlobalManager::FillBoxWithCache(item, L"netfish/reward_item.xml");
	return item;
}

void RewardProvider::FillElement(ui::Control *control, int index)
{
	std::wstring img;
	RewardItem* pItem = dynamic_cast<RewardItem*>(control);
	if (m_vTasks[index].focus == 0) {
		img = m_vTasks[index].normal_ico.c_str();
	}
	else {
		img = m_vTasks[index].hot_ico.c_str();
	}
	std::wstring title = m_vTasks[index].sName.c_str();
	//std::wstring title = nbase::StringPrintf(L"%s [%02d]", m_vTasks[index].sName.c_str(), m_vTasks[index].nId);
	pItem->InitSubControls(img, title, index);

}

int RewardProvider::GetElementtCount()
{
	// 加锁
	nbase::NAutoLock auto_lock(&lock_);
	return m_vTasks.size();
}
void RewardProvider::SetData(int nTotal, vector<RewardTask> rtask)
{
	if (nTotal == m_nTotal) return;
	if (nTotal <= 0) return;

	lock_.Lock();
	m_vTasks.clear();
	m_vTasks = rtask;
	lock_.Unlock();

	// 通知TileBox数据总数变动
	EmitCountChanged();
}

void RewardProvider::SetTotal(int nTotal)
{
	if (nTotal == m_nTotal) return;
	if (nTotal <= 0) return;

	// 加锁
	lock_.Lock();
	m_vTasks.clear();
	for (auto i = 1; i <= nTotal; i++)
	{
		RewardTask task;
		task.nId = i;
		task.sName = L"任务名称";
		m_vTasks.emplace_back(task);
	}
	lock_.Unlock();

	// 通知TileBox数据总数变动
	EmitCountChanged();
}

void RewardProvider::RemoveTask(int nIndex)
{
	lock_.Lock();

	auto iter = m_vTasks.begin() + nIndex;
	m_vTasks.erase(iter);

	lock_.Unlock();

	// 通知TileBox数据总数变动
	EmitCountChanged();
}

void RewardProvider::ChangeTaskName(int nIndex, const std::wstring& sName)
{
	if (nIndex >= 0 && nIndex < (int)m_vTasks.size())
	{
		m_vTasks[nIndex].sName = sName;
	}

	// 发送数据变动通知
	//EmitDataChanged(nIndex, nIndex);
	EmitCountChanged();

}

void RewardProvider::ChangeTaskFocusInfo(int nType, int level, int focus, const std::wstring& sDesc)
{
	int nIndex = -1;

	for (auto t : m_vTasks) {
		if (t.nType == nType) {
			if (t.focus != focus || t.maxLevel != level) {
				nIndex = t.nId;
				break;
			}
			else {
				return;
			}
			
		}
	}

	if (nIndex == -1) {
		return;
	}

	if (nIndex >= 0 && nIndex < (int)m_vTasks.size())
	{
		m_vTasks[nIndex].focus = focus;
		m_vTasks[nIndex].sDesc = sDesc;
		m_vTasks[nIndex].maxLevel = level;

	}

	// 发送数据变动通知
	//EmitDataChanged(nIndex, nIndex);

	EmitCountChanged();

}

void RewardProvider::UpdateReward(int nType, int focus, const std::wstring& sDesc)
{
	int nIndex = -1;

	for (auto t : m_vTasks) {
		if (t.nType == nType) {
			nIndex = t.nId;
			break;
		}
	}

	if (nIndex == -1) {
		return;
	}

	if (nIndex >= 0 && nIndex < (int)m_vTasks.size())
	{
		m_vTasks[nIndex].focus = focus;
		m_vTasks[nIndex].sDesc = sDesc;
	}

	//发送数据变动通知
	//EmitDataChanged(nIndex, nIndex);
	EmitCountChanged();

}
void RewardProvider::UpdateIcon(int nType, int focusIcon)
{
	int nIndex = -1;

	for (auto t : m_vTasks) {
		if (t.nType == nType) {
			nIndex = t.nId;
			break;
		}
	}

	if (nIndex == -1) {
		return;
	}

	if (nIndex >= 0 && nIndex < (int)m_vTasks.size())
	{
		m_vTasks[nIndex].focus = focusIcon;
	}

	// 发送数据变动通知
	//EmitDataChanged(nIndex, nIndex);

	EmitCountChanged();

}

void RewardProvider::OnClicked(int nIndex, int x, int y, int w, int h)
{
	//1.判断是否满足奖励领取条件
	//2.弹框提示

	int nType = -1;

	for (auto t : m_vTasks) {
		if (t.nId == nIndex) {
			nType = t.nType;
			break;
		}
	}

	if (nType == -1) {
		return;
	}
	if (m_OnItemClick) {
		m_OnItemClick(nType,m_vTasks[nIndex].focus,x, y, w, h,m_vTasks[nIndex].sDesc);
	}
}

void RewardProvider::SetOnItemClick(OnItemClick itemClick)
{
	m_OnItemClick = itemClick;
}



