#pragma once

// 从 ui::ListContainerElement 中继承所有可用功能
class RewardItem : public ui::ListContainerElement
{
public:
	RewardItem();
	~RewardItem();
	
	// 提供外部调用来初始化 item 数据
	void InitSubControls(const std::wstring& img, const std::wstring& title, int nDataIndex);
private:
	bool OnRemove(ui::EventArgs* args);
	//领取奖励
	bool OnRewardGot(ui::EventArgs* args);

private:
	ui::ListBox*	list_box_;

	ui::Label*		label_title_;

	ui::Button*		btn_reward_;
	int64_t         t_time;
	int m_nDataIndex;
};

