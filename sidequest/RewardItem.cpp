#include "stdafx.h"


RewardItem::RewardItem()
	:btn_reward_(nullptr)
{
}


RewardItem::~RewardItem()
= default;

void RewardItem::InitSubControls(const std::wstring& img, const std::wstring& title, int nDataIndex)
{
	// 查找 Item 下的控件
	if (btn_reward_ == nullptr)
	{
		btn_reward_ = dynamic_cast<ui::Button*>(FindSubControl(L"reward_img"));
		label_title_ = dynamic_cast<ui::Label*>(FindSubControl(L"reward_alisa"));
		// 绑定删除任务处理函数
		btn_reward_->AttachClick(nbase::Bind(&RewardItem::OnRewardGot, this, std::placeholders::_1));
	}
	btn_reward_->SetBkImage(img);
	label_title_->SetText(nbase::StringPrintf(L"%s", title.c_str()));
	m_nDataIndex = nDataIndex;

}

bool RewardItem::OnRewardGot(ui::EventArgs* args)
{
	
	VirtualTileBox* pTileBox = dynamic_cast<VirtualTileBox*>(m_pOwner);
	RewardProvider* pProvider = dynamic_cast<RewardProvider*>(pTileBox->GetDataProvider());
	
	int x = this->GetPos().left;
	int y = this->GetPos().top;
	int w = this->GetPos().right - this->GetPos().left;
	int h = this->GetPos().bottom - this->GetPos().top;
	pProvider->OnClicked(m_nDataIndex,x,y,w,h);

	return true;
}

bool RewardItem::OnRemove(ui::EventArgs* args)
{
	// 删除时，只需删除数据就可以了，不要删除界面上的元素
	VirtualTileBox* pTileBox = dynamic_cast<VirtualTileBox*>(m_pOwner);
	RewardProvider* pProvider = dynamic_cast<RewardProvider*>(pTileBox->GetDataProvider());
	pProvider->RemoveTask(m_nDataIndex);
	return true;
}
