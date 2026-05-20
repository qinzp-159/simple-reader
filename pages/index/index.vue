<template>
	<view class="wrap">
		<!-- 页头 -->
		<view class="page-header">
			<text class="page-title">一周健康趋势</text>
			<text class="page-date">{{dateRange}}</text>
		</view>

		<!-- 心率 -->
		<view class="section" style="border-top:5rpx solid #f5222d;">
			<view class="section-body">
				<view class="section-left">
					<view class="section-title">
						<text class="section-icon" style="background:rgba(245,34,45,0.1);">❤️</text>
						<text class="section-name">心率</text>
					</view>
					<view class="avg-row">
						<text class="avg-num">{{avgHeartRate}}</text>
						<text class="avg-unit">bpm</text>
					</view>
					<text class="avg-hint">平均心率</text>
				</view>
				<view class="chart-box" id="hrChart"
					:prop="hrChartData" :change:prop="bindChart.bindHrChart">
				</view>
			</view>
		</view>

		<!-- 血氧 -->
		<view class="section" style="border-top:5rpx solid #13c2c2;">
			<view class="section-body">
				<view class="section-left">
					<view class="section-title">
						<text class="section-icon" style="background:rgba(19,194,194,0.1);">🩸</text>
						<text class="section-name">血氧</text>
					</view>
					<view class="avg-row">
						<text class="avg-num">{{avgOxygen}}</text>
						<text class="avg-unit">%</text>
					</view>
					<text class="avg-hint">平均血氧</text>
				</view>
				<view class="chart-box" id="spo2Chart"
					:prop="spo2ChartData" :change:prop="bindChart.bindSpo2Chart">
				</view>
			</view>
		</view>

		<!-- 血压 -->
		<view class="section" style="border-top:5rpx solid #722ed1;">
			<view class="section-body">
				<view class="section-left" style="width:180rpx;">
					<view class="section-title">
						<text class="section-icon" style="background:rgba(114,46,209,0.1);">📈</text>
						<text class="section-name">血压</text>
					</view>
					<view class="bp-item">
						<view class="bp-dot" style="background:#f5222d;"></view>
						<text class="bp-label-text">收缩压</text>
					</view>
					<view class="avg-row" style="margin-left:22rpx;">
						<text class="avg-num">{{avgSBP}}</text>
						<text class="avg-unit">mmHg</text>
					</view>
					<view class="bp-item" style="margin-top:6rpx;">
						<view class="bp-dot" style="background:#2f54eb;"></view>
						<text class="bp-label-text">舒张压</text>
					</view>
					<view class="avg-row" style="margin-left:22rpx;">
						<text class="avg-num">{{avgDBP}}</text>
						<text class="avg-unit">mmHg</text>
					</view>
					<text class="avg-hint">平均血压</text>
				</view>
				<view class="chart-box" id="bpChart" style="height:340rpx;"
					:prop="bpChartData" :change:prop="bindChart.bindBpChart">
				</view>
			</view>
		</view>

		<!-- 报警状态 -->
		<view class="section alarm-section" :class="{'alarm-active': beep_flag == 1}" style="border-top:5rpx solid #f5222d;">
			<view class="section-title">
				<text class="section-icon" style="background:rgba(245,34,45,0.08);">{{beep_flag == 1 ? '🔴' : '🟢'}}</text>
				<text class="section-name">报警状态</text>
			</view>
			<view class="avg-row">
				<text class="avg-num alarm-text">{{beep_flag == 1 ? '血压异常' : '正常'}}</text>
			</view>
		</view>

		<!-- 血压阈值设置 -->
		<view class="section setting-section" style="border-top:5rpx solid #1890ff;">
			<view class="section-title">
				<text class="section-icon" style="background:rgba(24,144,255,0.1);">⚙️</text>
				<text class="section-name">血压阈值设置</text>
			</view>
			<view class="input-item">
				<text class="input-label">收缩压上限(SBP_max)</text>
				<view class="input-row">
					<input v-model.number="SBP_max" type="number" placeholder="请输入" />
					<button class="mini-btn" @click="saveSBPmax">保存</button>
				</view>
			</view>
			<view class="input-item">
				<text class="input-label">收缩压下限(SBP_min)</text>
				<view class="input-row">
					<input v-model.number="SBP_min" type="number" placeholder="请输入" />
					<button class="mini-btn" @click="saveSBPmin">保存</button>
				</view>
			</view>
			<view class="input-item">
				<text class="input-label">舒张压上限(DBP_max)</text>
				<view class="input-row">
					<input v-model.number="DBP_max" type="number" placeholder="请输入" />
					<button class="mini-btn" @click="saveDBPmax">保存</button>
				</view>
			</view>
			<view class="input-item">
				<text class="input-label">舒张压下限(DBP_min)</text>
				<view class="input-row">
					<input v-model.number="DBP_min" type="number" placeholder="请输入" />
					<button class="mini-btn" @click="saveDBPmin">保存</button>
				</view>
			</view>
		</view>

		<!-- 底部提示 -->
		<view class="footer-tip">
			<text>数据仅供参考，不作为医疗诊断依据</text>
		</view>
	</view>
</template>

<script>
	export default {
		data() {
			return {
				token: '',
				apiBase: 'http://api.nlecloud.com',
				deviceId: '1474488',
				account: '18361272062',
				password: 'qzpzuishuai159',
				beep_flag: '',

				// 血压阈值
				SBP_max: '',
				SBP_min: '',
				DBP_max: '',
				DBP_min: '',

				// 一周趋势
				dateRange: '',
				dates: [],
				heartRateList: [],
				oxygenList: [],
				sbpList: [],
				dbpList: [],
				avgHeartRate: '--',
				avgOxygen: '--',
				avgSBP: '--',
				avgDBP: '--',
				hrChartData: null,
				spo2ChartData: null,
				bpChartData: null,
			}
		},
		onLoad() {
			const cachedToken = uni.getStorageSync('nleAccessToken') || '';
			this.token = this.isValidAccessToken(cachedToken) ? cachedToken : '';
			if (cachedToken && !this.token) {
				uni.removeStorageSync('nleAccessToken');
			}
			this.initDateRange();
			this.initEmptyData();
			this.loginAndRefresh();
		},
		onShow() {
			if (this.token) {
				this.refreshCloudData();
			}
			this.alarmInterval = setInterval(() => {
				if (this.token) {
					this.fetchAlarmStatus();
				}
			}, 5000);
		},
		onHide() {
			clearInterval(this.alarmInterval);
		},
		methods: {
			loginAndRefresh() {
				if (this.token) {
					this.refreshCloudData();
					return;
				}
				this.loginNleCloud(() => {
					this.refreshCloudData();
				});
			},

			refreshCloudData() {
				this.fetchAlarmStatus();
				this.fetchHistoryData();
			},

			clearNleToken() {
				this.token = '';
				uni.removeStorageSync('nleAccessToken');
			},

			isValidAccessToken(token) {
				return typeof token === 'string' && /^[A-Za-z0-9]+$/.test(token);
			},

			// 获取报警状态
			fetchAlarmStatus() {
				this.requestNleCloud({
					url: '/Devices/Datas',
					method: 'GET',
					data: {
						devIds: this.deviceId
					},
					success: (res) => {
						console.log('NLECloud最新Datas返回:', this.getLatestDatas(res.data));
						this.applySensorValues(this.getLatestDatas(res.data));
					},
					fail: (err) => {
						console.error('请求失败:', err);
					}
				});
			},
			
			// 保存阈值
			saveSBPmax() {
				this.sendOneParam('SBP_max', this.SBP_max)
			},
			saveSBPmin() {
				this.sendOneParam('SBP_min', this.SBP_min)
			},
			saveDBPmax() {
				this.sendOneParam('DBP_max', this.DBP_max)
			},
			saveDBPmin() {
				this.sendOneParam('DBP_min', this.DBP_min)
			},
			
			// 统一发送单个参数
			sendOneParam(key, value) {
				this.requestNleCloud({
					url: `/Cmds?deviceId=${this.deviceId}&apiTag=${key}&data=${encodeURIComponent(value)}`,
					method: 'POST',
					data: {
						deviceId: this.deviceId,
						apiTag: key,
						data: value
					},
					success: (res) => {
						if (res.data && (res.data.Status === 0 || res.data.StatusCode === 1 || res.data.StatusCode === 2)) {
							uni.showToast({ title: '下发成功', icon: 'success' });
						} else {
							uni.showToast({ title: '下发失败', icon: 'none' });
						}
					},
				});
			},

			// ========== 一周趋势相关方法 ==========
			initDateRange() {
				const now = new Date();
				const dates = [];
				for (let i = 6; i >= 0; i--) {
					const d = new Date(now);
					d.setDate(d.getDate() - i);
					dates.push(d);
				}
				this.dates = dates;
				const fmt = (d) => `${d.getMonth() + 1}月${d.getDate()}日`;
				this.dateRange = `${fmt(dates[0])} ~ ${fmt(dates[6])}`;
			},

			initEmptyData() {
				this.heartRateList = this.dates.map(() => null);
				this.oxygenList = this.dates.map(() => null);
				this.sbpList = this.dates.map(() => null);
				this.dbpList = this.dates.map(() => null);
				this.updateCharts();
			},

			calcAvg(arr) {
				const valid = arr.map(v => Number(v)).filter(v => Number.isFinite(v));
				if (valid.length === 0) return '--';
				return Math.round(valid.reduce((a, b) => a + b, 0) / valid.length);
			},

			// ========== 后端接口：OneNET 云平台历史数据 ==========
			fetchHistoryData() {
				const now = new Date();
				const sevenDaysAgo = new Date(now);
				sevenDaysAgo.setDate(sevenDaysAgo.getDate() - 6);
				sevenDaysAgo.setHours(0, 0, 0, 0);

				this.requestNleCloud({
					url: `/devices/${this.deviceId}/Datas`,
					method: 'GET',
					data: {
						apiTags: 'Heart_rate,Blood_oxygen,High_pressure,Low_tension',
						startDate: this.formatDateTime(sevenDaysAgo),
						endDate: this.formatDateTime(now),
						pageSize: 1000,
						pageIndex: 1
					},
					success: (res) => {
						const points = res.data?.ResultObj?.DataPoints || [];
						console.log('NLECloud历史Datas返回:', points.map(item => ({
							ApiTag: item.ApiTag,
							Count: item.PointDTO?.length || 0
						})));
						if (!points.length) {
							this.fetchAlarmStatus();
							return;
						}
						const pointMap = {};
						points.forEach(item => {
							pointMap[item.ApiTag] = this.groupByDay(item.PointDTO || [], item.ApiTag);
						});
						this.heartRateList = pointMap.Heart_rate || this.heartRateList;
						this.oxygenList = pointMap.Blood_oxygen || this.oxygenList;
						this.sbpList = pointMap.High_pressure || this.sbpList;
						this.dbpList = pointMap.Low_tension || this.dbpList;
						this.updateCharts();
					},
					fail: () => {
						this.fetchAlarmStatus();
					}
				});
			},

			// 将云平台时间序列按日分组取每日平均
			groupByDay(list, apiTag) {
				const dayMap = {};
				this.dates.forEach(d => {
					const key = `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`;
					dayMap[key] = [];
				});
				list.forEach(item => {
					const d = new Date(item.RecordTime || item.time || item.Time);
					const key = `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`;
					if (dayMap[key] !== undefined) {
						const value = Number(item.Value ?? item.value);
						if (this.isValidSensorValue(apiTag, value)) dayMap[key].push(value);
					}
				});
				return this.dates.map(d => {
					const key = `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`;
					const arr = dayMap[key];
					if (!arr || arr.length === 0) return null;
					return Math.round(arr.reduce((a, b) => a + b, 0) / arr.length);
				});
			},

			// 模拟数据（接入云平台后删除）
			useMockData() {
				this.heartRateList = [68, 66, 69, 71, 74, 70, 72];
				this.oxygenList = [97, 96, 97, 98, 97, 96, 97];
				this.sbpList = [118, 115, 117, 119, 116, 118, 117];
				this.dbpList = [76, 74, 75, 77, 73, 75, 76];
				this.updateCharts();
			},

			isValidSensorValue(apiTag, value) {
				if (!Number.isFinite(value)) return false;
				if (apiTag === 'beep_flag') return value === 0 || value === 1;
				return value > 0;
			},

			formatDateTime(date) {
				const pad = (num) => String(num).padStart(2, '0');
				return `${date.getFullYear()}-${pad(date.getMonth() + 1)}-${pad(date.getDate())} ${pad(date.getHours())}:${pad(date.getMinutes())}:${pad(date.getSeconds())}`;
			},

			requestNleCloud(options) {
				const request = () => {
					if (!this.isValidAccessToken(this.token)) {
						this.clearNleToken();
						this.loginNleCloud(() => {
							this.requestNleCloud(options);
						});
						return;
					}
					uni.request({
						url: `${this.apiBase}${options.url}`,
						method: options.method || 'GET',
						data: options.data || {},
						header: {
							AccessToken: this.token
						},
						success: (res) => {
							const msg = String(res.data?.Msg || '');
							if (res.statusCode === 401 || /token|AccessToken|授权|登录过期/.test(msg)) {
								this.clearNleToken();
								this.loginNleCloud(() => {
									this.requestNleCloud(options);
								});
								return;
							}
							if (options.success) options.success(res);
						},
						fail: options.fail
					});
				};
				if (this.token) {
					request();
					return;
				}
				this.loginNleCloud(request);
			},

			loginNleCloud(callback) {
				if (!this.account || !this.password) {
					uni.showToast({ title: '请先填写NLECloud账号密码或AccessToken', icon: 'none' });
					return;
				}
				uni.request({
					url: `${this.apiBase}/Users/Login`,
					method: 'POST',
					data: {
						Account: this.account,
						Password: this.password,
						IsRememberMe: true
					},
					success: (res) => {
						console.log('NLECloud登录返回:', res.data);
						const accessToken = res.data?.ResultObj?.AccessToken;
						if (accessToken) {
							this.token = accessToken;
							uni.setStorageSync('nleAccessToken', accessToken);
							if (callback) callback();
						} else {
							uni.showToast({ title: 'NLECloud登录失败', icon: 'none' });
						}
					},
					fail: () => {
						uni.showToast({ title: 'NLECloud登录失败', icon: 'none' });
					}
				});
			},

			getLatestDatas(data) {
				const result = data?.ResultObj || [];
				const device = result.find(item => String(item.DeviceID) === String(this.deviceId)) || result[0];
				const datas = {};
				(device?.Datas || []).forEach(item => {
					datas[item.ApiTag] = item.Value;
				});
				return datas;
			},

			applySensorValues(datas) {
				const index = this.dates.length - 1;
				const readNumber = (key) => {
					const value = Number(datas[key]);
					return Number.isFinite(value) ? value : null;
				};
				const heartRate = readNumber('Heart_rate');
				const oxygen = readNumber('Blood_oxygen');
				const sbp = readNumber('High_pressure');
				const dbp = readNumber('Low_tension');
				const beep = readNumber('beep_flag');
				if (heartRate !== null) this.heartRateList.splice(index, 1, heartRate);
				if (oxygen !== null) this.oxygenList.splice(index, 1, oxygen);
				if (sbp !== null) this.sbpList.splice(index, 1, sbp);
				if (dbp !== null) this.dbpList.splice(index, 1, dbp);
				if (beep !== null) this.beep_flag = beep;
				this.updateCharts();
			},

			updateCharts() {
				const dateLabels = this.dates.map(d => `${d.getMonth() + 1}/${d.getDate()}`);
				this.avgHeartRate = this.calcAvg(this.heartRateList);
				this.avgOxygen = this.calcAvg(this.oxygenList);
				this.avgSBP = this.calcAvg(this.sbpList);
				this.avgDBP = this.calcAvg(this.dbpList);

				this.hrChartData = JSON.parse(JSON.stringify({
					dates: dateLabels, values: this.heartRateList,
					color: '#f5222d', min: 40, max: 120
				}));
				this.spo2ChartData = JSON.parse(JSON.stringify({
					dates: dateLabels, values: this.oxygenList,
					color: '#13c2c2', min: 90, max: 100
				}));
				this.bpChartData = JSON.parse(JSON.stringify({
					dates: dateLabels,
					sbp: this.sbpList, dbp: this.dbpList,
					sbpColor: '#f5222d', dbpColor: '#2f54eb',
					min: 50, max: 160
				}));
			},
		}
	}
</script>

<!-- renderjs：在视图层运行 ECharts（支持 App + H5） -->
<script module="bindChart" lang="renderjs">
	let echarts = null;
	let hrInstance = null;
	let spo2Instance = null;
	let bpInstance = null;

	function loadEcharts() {
		return new Promise((resolve, reject) => {
			if (echarts) return resolve(echarts);
			const script = document.createElement('script');
			script.src = 'https://cdn.jsdelivr.net/npm/echarts@5.4.3/dist/echarts.min.js';
			script.onload = () => {
				echarts = window.echarts;
				resolve(echarts);
			};
			script.onerror = reject;
			document.head.appendChild(script);
		});
	}

	function buildLineOption(data) {
		return {
			grid: { left: 10, right: 10, top: 20, bottom: 24, containLabel: true },
			xAxis: {
				type: 'category', data: data.dates, boundaryGap: false,
				axisLine: { show: false }, axisTick: { show: false },
				axisLabel: { color: '#86909c', fontSize: 11 }
			},
			yAxis: {
				type: 'value', min: data.min, max: data.max, splitNumber: 4,
				splitLine: { lineStyle: { type: 'dashed', color: '#f0f0f0' } },
				axisLabel: { color: '#c0c0c0', fontSize: 10 },
				axisLine: { show: false }, axisTick: { show: false }
			},
			series: [{
				type: 'line', data: data.values, smooth: true,
				symbol: 'circle', symbolSize: 7,
				lineStyle: { width: 2.5, color: data.color },
				itemStyle: { color: data.color, borderColor: '#fff', borderWidth: 2 },
				areaStyle: {
					color: {
						type: 'linear', x: 0, y: 0, x2: 0, y2: 1,
						colorStops: [
							{ offset: 0, color: data.color + '25' },
							{ offset: 1, color: data.color + '03' }
						]
					}
				},
				label: { show: true, position: 'top', color: '#4e5969', fontSize: 11 }
			}]
		};
	}

	export default {
		methods: {
			bindHrChart(newVal) {
				if (!newVal) return;
				this.$nextTick(() => {
					loadEcharts().then(() => {
						const el = document.getElementById('hrChart');
						if (!el) return;
						if (hrInstance) hrInstance.dispose();
						hrInstance = echarts.init(el);
						hrInstance.setOption(buildLineOption(newVal));
					});
				});
			},
			bindSpo2Chart(newVal) {
				if (!newVal) return;
				this.$nextTick(() => {
					loadEcharts().then(() => {
						const el = document.getElementById('spo2Chart');
						if (!el) return;
						if (spo2Instance) spo2Instance.dispose();
						spo2Instance = echarts.init(el);
						spo2Instance.setOption(buildLineOption(newVal));
					});
				});
			},
			bindBpChart(newVal) {
				if (!newVal) return;
				this.$nextTick(() => {
					loadEcharts().then(() => {
						const el = document.getElementById('bpChart');
						if (!el) return;
						if (bpInstance) bpInstance.dispose();
						bpInstance = echarts.init(el);
						bpInstance.setOption({
							grid: { left: 10, right: 10, top: 20, bottom: 24, containLabel: true },
							xAxis: {
								type: 'category', data: newVal.dates, boundaryGap: false,
								axisLine: { show: false }, axisTick: { show: false },
								axisLabel: { color: '#86909c', fontSize: 11 }
							},
							yAxis: {
								type: 'value', min: newVal.min, max: newVal.max, splitNumber: 4,
								splitLine: { lineStyle: { type: 'dashed', color: '#f0f0f0' } },
								axisLabel: { color: '#c0c0c0', fontSize: 10 },
								axisLine: { show: false }, axisTick: { show: false }
							},
							series: [
								{
									name: '收缩压', type: 'line', data: newVal.sbp, smooth: true,
									symbol: 'circle', symbolSize: 7,
									lineStyle: { width: 2.5, color: newVal.sbpColor },
									itemStyle: { color: newVal.sbpColor, borderColor: '#fff', borderWidth: 2 },
									label: { show: true, position: 'top', color: '#4e5969', fontSize: 10 }
								},
								{
									name: '舒张压', type: 'line', data: newVal.dbp, smooth: true,
									symbol: 'circle', symbolSize: 7,
									lineStyle: { width: 2.5, color: newVal.dbpColor },
									itemStyle: { color: newVal.dbpColor, borderColor: '#fff', borderWidth: 2 },
									label: { show: true, position: 'bottom', color: '#4e5969', fontSize: 10 }
								}
							]
						});
					});
				});
			}
		}
	}
</script>

<style scoped>
	.wrap {
		padding: 0 24rpx calc(40rpx + env(safe-area-inset-bottom));
		padding-bottom: calc(40rpx + constant(safe-area-inset-bottom));
		background: #f2f4f7;
		min-height: 100vh;
		box-sizing: border-box;
	}

	/* 页头 */
	.page-header {
		text-align: center;
		padding: 40rpx 0 24rpx;
	}
	.page-title {
		font-size: 30rpx;
		font-weight: 600;
		color: #1d2129;
		display: block;
	}
	.page-date {
		font-size: 22rpx;
		color: #999;
		margin-top: 4rpx;
		display: block;
	}

	/* 每个指标区域：卡片 */
	.section {
		background: #ffffff;
		border-radius: 20rpx;
		padding: 24rpx 24rpx 20rpx;
		margin-bottom: 20rpx;
		box-shadow: 0 4rpx 20rpx rgba(0, 0, 0, 0.07);
		overflow: hidden;
	}

	/* 左右并排主体 */
	.section-body {
		display: flex;
		align-items: flex-start;
	}

	/* 左侧：固定宽度，放图标+均值+标签 */
	.section-left {
		width: 160rpx;
		flex-shrink: 0;
		display: flex;
		flex-direction: column;
		justify-content: space-between;
		align-self: stretch;
	}

	/* 区域标题：图标 + 名称 */
	.section-title {
		display: flex;
		align-items: center;
		margin-bottom: 0;
	}
	.section-icon {
		font-size: 24rpx;
		margin-right: 10rpx;
		width: 52rpx;
		height: 52rpx;
		line-height: 52rpx;
		text-align: center;
		border-radius: 50%;
		display: inline-block;
	}
	.section-name {
		font-size: 22rpx;
		font-weight: 600;
		color: #333;
	}

	/* 均值数字+单位 */
	.avg-row {
		display: flex;
		align-items: baseline;
	}
	.avg-num {
		font-size: 40rpx;
		font-weight: 700;
		color: #1d2129;
		line-height: 1.2;
	}
	.avg-unit {
		font-size: 18rpx;
		color: #999;
		margin-left: 4rpx;
	}
	.avg-hint {
		font-size: 18rpx;
		color: #bbb;
		display: block;
		margin-top: 2rpx;
	}

	/* 图表：占满右侧剩余宽度 */
	.chart-box {
		flex: 1;
		height: 260rpx;
		min-width: 0;
	}

	/* 血压：收缩压/舒张压上下排列 */
	.bp-item {
		display: flex;
		align-items: center;
		margin-bottom: 0;
	}
	.bp-dot {
		width: 12rpx;
		height: 12rpx;
		border-radius: 50%;
		margin-right: 5rpx;
		flex-shrink: 0;
	}
	.bp-label-text {
		font-size: 18rpx;
		color: #999;
	}

	/* 报警卡片 */
	.alarm-section {
		padding-bottom: 24rpx;
	}

	/* 报警 */
	.alarm-text {
		color: #86909c;
		font-size: 36rpx;
	}
	.alarm-active .alarm-text {
		color: #f5222d;
		animation: alarmFlash 1s infinite;
	}
	@keyframes alarmFlash {
		0%   { opacity: 1; }
		50%  { opacity: 0.5; }
		100% { opacity: 1; }
	}

	/* 阈值设置卡片 */
	.setting-section .input-item {
		padding: 12rpx 0;
		border-bottom: 1rpx solid #f5f5f5;
	}
	.setting-section .input-item:last-child {
		border-bottom: none;
	}
	.input-label {
		font-size: 22rpx;
		color: #666;
		margin-bottom: 8rpx;
		display: block;
	}
	.input-row {
		display: flex;
		align-items: center;
		gap: 12rpx;
	}
	.input-row input {
		flex: 1;
		min-width: 0;
		text-align: right;
		font-size: 26rpx;
		padding: 10rpx 12rpx;
		border: 1rpx solid #e5e6eb;
		border-radius: 8rpx;
		background: #f7f8fa;
	}
	.mini-btn {
		background: #1890ff;
		color: #fff;
		font-size: 22rpx;
		padding: 10rpx 24rpx;
		border-radius: 8rpx;
		line-height: 1.2;
		flex-shrink: 0;
		white-space: nowrap;
	}

	/* 底部 */
	.footer-tip {
		text-align: center;
		padding: 8rpx 0 16rpx;
	}
	.footer-tip text {
		font-size: 20rpx;
		color: #ccc;
	}
</style>